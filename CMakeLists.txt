cmake_minimum_required(VERSION 3.8)

if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project(lab3)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
    Catch2
    URL https://github.com/catchorg/Catch2/archive/refs/tags/v3.5.2.zip
)
FetchContent_MakeAvailable(Catch2)

add_library(core 
    core/include/simple.h 
    core/include/transfer.h 
    core/include/hub.h 
    core/include/table.h 
    core/include/iterator.h 
    core/include/line.h 
    core/include/metro.h
    core/src/simple.cpp
    core/src/transfer.cpp
    core/src/hub.cpp 
    core/src/line.cpp 
    core/src/metro.cpp
)

target_include_directories(core PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}/core/include
)

add_library(app
    app/src/menu.cpp
    app/include/menu.h
 "app/src/main.cpp")

target_include_directories(app PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}/app/include
    ${CMAKE_CURRENT_SOURCE_DIR}/core/include  
)
target_link_libraries(app PRIVATE core)

add_executable(lab3 
 "app/src/main.cpp"
)

target_include_directories(lab3 PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}/app/include
    ${CMAKE_CURRENT_SOURCE_DIR}/core/include
)
target_link_libraries(lab3 PRIVATE app core)

 add_executable(lab3_timer 
    "timer/main_time.cpp"
)

target_include_directories(lab3_timer PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}/app/include
    ${CMAKE_CURRENT_SOURCE_DIR}/core/include
)
target_link_libraries(lab3_timer PRIVATE app core)

add_executable(lab3_tests 
    tests/simple_test.cpp
    tests/transfer_test.cpp
    tests/hub_test.cpp
    tests/iterator_test.cpp 
    tests/table_test.cpp 
    tests/line_test.cpp 
    tests/metro_test.cpp
)

target_include_directories(lab3_tests PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}/core/include
    ${CMAKE_CURRENT_SOURCE_DIR}/app/include
)
target_link_libraries(lab3_tests PRIVATE core Catch2::Catch2WithMain)

enable_testing()
add_test(NAME lab3_tests COMMAND lab3_tests)