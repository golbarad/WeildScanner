#!/bin/bash
set -e

opencv_version=4.14.0

select_cmake () {
  local candidate
  local -a candidates
  if [[ -n ${CMAKE_BIN:-} ]]; then
    candidates=("$CMAKE_BIN")
  else
    candidates=(cmake /usr/bin/cmake)
  fi

  for candidate in "${candidates[@]}"; do
    if command -v "$candidate" >/dev/null &&
       "$candidate" -P "$build_root/check-https.cmake"; then
      cmake_bin=$(command -v "$candidate")
      return
    fi
  done

  echo "A CMake executable with working HTTPS is required. Set CMAKE_BIN to its absolute path." >&2
  exit 1
}

install_opencv () {
  local cuda_mode=${OPENCV_CUDA:-auto}
  local nvcc cuda_root build_root cmake_bin
  local with_cuda=OFF
  local -a cuda_args=() compiler_args=()

  case "$cuda_mode" in
    auto|ON|OFF) ;;
    *) echo "OPENCV_CUDA must be auto, ON or OFF." >&2; exit 1 ;;
  esac

  if [[ "$cuda_mode" != OFF ]]; then
    if [[ -n ${CUDA_TOOLKIT_ROOT_DIR:-} ]]; then
      nvcc="$CUDA_TOOLKIT_ROOT_DIR/bin/nvcc"
    else
      nvcc=$(command -v nvcc || true)
      nvcc=${nvcc:-/usr/local/cuda/bin/nvcc}
    fi

    if [[ -x "$nvcc" ]] && "$nvcc" --version >/dev/null; then
      nvcc=$(readlink -f "$nvcc")
      cuda_root=$(dirname "$(dirname "$nvcc")")
      with_cuda=ON
    elif [[ "$cuda_mode" == ON ]]; then
      echo "CUDA Toolkit not found. Set CUDA_TOOLKIT_ROOT_DIR to the toolkit directory." >&2
      exit 1
    else
      echo "CUDA Toolkit not found. Building OpenCV for CPU."
    fi
  fi

  # Check if the file /proc/device-tree/model exists
  if [ -e "/proc/device-tree/model" ]; then
      # Read the model information from /proc/device-tree/model and remove null bytes
      model=$(tr -d '\0' < /proc/device-tree/model)
      # Check if the model information contains "Jetson Nano Orion"
      echo ""
      if [[ $model == *"Orin"* ]]; then
          echo "Detecting a Jetson Nano Orin."
	  # Use always "-j 4"
          NO_JOB=4
          ARCH=8.7
      elif [[ $model == *"Jetson Nano"* ]]; then
          echo "Detecting a regular Jetson Nano."

	# Check GCC version
	GCC_MAJOR_VERSION=$(gcc -dumpversion | cut -d. -f1)
	if [[ "$with_cuda" == ON && "$GCC_MAJOR_VERSION" -ge 9 ]]; then
		  echo ""
		  echo "Detected GCC version $GCC_MAJOR_VERSION, which is too new for Jetson Nano CUDA compatibility."
		  echo "OpenCV will fail to compile with this version."
		  echo ""
	
		  if [ -x /usr/bin/gcc-8 ] && [ -x /usr/bin/g++-8 ]; then
		      echo "GCC 8 is available on your system."
	
		      printf "Do you want to temporarily switch to GCC 8 for this installation (Y/n)? "
		      read confirm_switch
	
		      if [[ "$confirm_switch" != "${confirm_switch#[Nn]}" ]]; then
			  echo "Aborting installation as requested."
			  exit 1
		      fi
	
		      echo "Using GCC 8 for this build..."
		      compiler_args=(-D CMAKE_C_COMPILER=/usr/bin/gcc-8
		                     -D CMAKE_CXX_COMPILER=/usr/bin/g++-8
		                     -D CUDA_HOST_COMPILER=/usr/bin/g++-8)
		  else
		      echo "GCC 8 is not installed. Please install it using:"
		      echo "  sudo apt-get install gcc-8 g++-8"
		      exit 1
		  fi
	fi
	
          ARCH=5.3
					# Use "-j 4" only swap space is larger than 5.5GB
					FREE_MEM="$(free -m | awk '/^Swap/ {print $2}')"
					if [[ "$FREE_MEM" -gt "5500" ]]; then
						NO_JOB=4
					else
						echo "Due to limited swap, make only uses 1 core"
						NO_JOB=1
					fi
      else
          echo "Unable to determine the Jetson Nano model."
          exit 1
      fi
      echo ""
  else
      echo "Error: /proc/device-tree/model not found. Are you sure this is a Jetson Nano?"
      exit 1
  fi
  
  if [[ "$with_cuda" == ON ]]; then
    cuda_args=(-D "CUDA_TOOLKIT_ROOT_DIR=$cuda_root"
               -D "CUDA_NVCC_EXECUTABLE=$nvcc"
               -D "CUDA_ARCH_BIN=$ARCH"
               -D CUDA_ARCH_PTX=
               -D CUDA_FAST_MATH=ON
               -D ENABLE_CONFIG_VERIFICATION=ON)
  fi

  build_root=$(mktemp -d "$HOME/opencv-$opencv_version.XXXXXXXX")
  echo "Building OpenCV $opencv_version in $build_root (CUDA: $with_cuda)"
  
  # install the Jetson Nano dependencies first
  if [[ $model == *"Jetson Nano"* ]]; then
    sudo apt-get install -y build-essential git unzip pkg-config zlib1g-dev
    sudo apt-get install -y python3-dev python3-numpy
    sudo apt-get install -y gstreamer1.0-tools libgstreamer-plugins-base1.0-dev
    sudo apt-get install -y libgstreamer-plugins-good1.0-dev
    sudo apt-get install -y libtbb2 libgtk-3-dev libxine2-dev
  fi
  
  if [ -f /etc/os-release ]; then
      # Source the /etc/os-release file to get variables
      . /etc/os-release
      # Extract the major version number from VERSION_ID
      VERSION_MAJOR=$(echo "$VERSION_ID" | cut -d'.' -f1)
      # Check if the extracted major version is 22 or earlier
      if [ "$VERSION_MAJOR" = "22" ]; then
          sudo apt-get install -y libswresample-dev libdc1394-dev
      else
	  sudo apt-get install -y libavresample-dev libdc1394-22-dev
      fi
  else
      sudo apt-get install -y libavresample-dev libdc1394-22-dev
  fi

  # install the common dependencies
  sudo apt-get install -y cmake
  cat > "$build_root/check-https.cmake" <<'CMAKE'
cmake_minimum_required(VERSION 3.7)
file(DOWNLOAD "https://raw.githubusercontent.com/opencv/opencv/4.14.0/LICENSE"
     "${CMAKE_CURRENT_LIST_DIR}/https-check.txt" STATUS result TIMEOUT 20 TLS_VERIFY ON)
list(GET result 0 status)
if(NOT status EQUAL 0)
  list(GET result 1 message)
  message(FATAL_ERROR "${CMAKE_COMMAND}: HTTPS check failed: ${message}")
endif()
CMAKE
  select_cmake
  echo "Using CMake: $cmake_bin"
  sudo apt-get install -y libjpeg-dev libjpeg8-dev libjpeg-turbo8-dev
  sudo apt-get install -y libpng-dev libtiff-dev libglew-dev
  sudo apt-get install -y libavcodec-dev libavformat-dev libswscale-dev
  sudo apt-get install -y libgtk2.0-dev libgtk-3-dev libcanberra-gtk*
  sudo apt-get install -y python3-pip
  sudo apt-get install -y libxvidcore-dev libx264-dev
  sudo apt-get install -y libtbb-dev libxine2-dev
  sudo apt-get install -y libv4l-dev v4l-utils qv4l2
  sudo apt-get install -y libtesseract-dev libpostproc-dev
  sudo apt-get install -y libvorbis-dev
  sudo apt-get install -y libfaac-dev libmp3lame-dev libtheora-dev
  sudo apt-get install -y libopencore-amrnb-dev libopencore-amrwb-dev
  sudo apt-get install -y libopenblas-dev libatlas-base-dev libblas-dev
  sudo apt-get install -y liblapack-dev liblapacke-dev libeigen3-dev gfortran
  sudo apt-get install -y libhdf5-dev libprotobuf-dev protobuf-compiler
  sudo apt-get install -y libgoogle-glog-dev libgflags-dev
 
  git clone --depth=1 --branch "$opencv_version" https://github.com/opencv/opencv.git "$build_root/opencv"
  git clone --depth=1 --branch "$opencv_version" https://github.com/opencv/opencv_contrib.git "$build_root/opencv_contrib"
  
  # set install dir
  cd "$build_root"
  mkdir build
  cd build
  
  # run cmake
  "$cmake_bin" -D CMAKE_BUILD_TYPE=RELEASE \
  -D CMAKE_INSTALL_PREFIX=/usr \
  -D "OPENCV_EXTRA_MODULES_PATH=$build_root/opencv_contrib/modules" \
  -D EIGEN_INCLUDE_PATH=/usr/include/eigen3 \
  -D WITH_OPENCL=OFF \
  -D "WITH_CUDA=$with_cuda" \
  -D ENABLE_FAST_MATH=ON \
  -D WITH_QT=5 \
  -D WITH_OPENMP=ON \
  -D BUILD_TIFF=ON \
  -D WITH_FFMPEG=ON \
  -D WITH_GSTREAMER=ON \
  -D WITH_TBB=ON \
  -D BUILD_TBB=ON \
  -D BUILD_TESTS=OFF \
  -D WITH_EIGEN=ON \
  -D WITH_V4L=ON \
  -D WITH_LIBV4L=ON \
  -D WITH_PROTOBUF=ON \
  -D OPENCV_ENABLE_NONFREE=ON \
  -D INSTALL_C_EXAMPLES=OFF \
  -D INSTALL_PYTHON_EXAMPLES=OFF \
  -D PYTHON3_PACKAGES_PATH=/usr/lib/python3/dist-packages \
  -D OPENCV_GENERATE_PKGCONFIG=ON \
  -D BUILD_EXAMPLES=OFF \
  -D CMAKE_CXX_FLAGS="-march=native -mtune=native" \
  -D CMAKE_C_FLAGS="-march=native -mtune=native" \
  "${compiler_args[@]}" "${cuda_args[@]}" "$build_root/opencv"
 
  make -j ${NO_JOB} 
  
  sudo make install
  sudo ldconfig
  
  # cleaning (frees 320 MB)
  make clean
  sudo apt-get update
  
  echo "Congratulations!"
  echo "You've successfully installed OpenCV 4.14.0 on your Nano"
}

install_opencv
