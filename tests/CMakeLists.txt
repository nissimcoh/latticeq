include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.tar.gz
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(latticeq_tests test_zn.cpp test_dn.cpp test_second_moment.cpp test_e8.cpp test_an.cpp)
target_link_libraries(latticeq_tests PRIVATE latticeq::latticeq GTest::gtest_main)

if(MSVC)
  target_compile_options(latticeq_tests PRIVATE /W4 /WX)
else()
  target_compile_options(latticeq_tests PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

if(LATTICEQ_SANITIZE)
  target_compile_options(latticeq_tests PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
  target_link_options(latticeq_tests PRIVATE -fsanitize=address,undefined)
endif()

include(GoogleTest)
gtest_discover_tests(latticeq_tests)
