set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)
set(CMAKE_C_COMPILER arm-none-eabi-gcc)
set(CMAKE_CXX_COMPILER arm-none-eabi-g++)

set(common_arm_options "-mcpu=cortex-m3 -mthumb -mfloat-abi=soft")

set(CMAKE_C_FLAGS_INIT "${common_arm_options}")
set(CMAKE_CXX_FLAGS_INIT "${common_arm_options}")

set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)   
