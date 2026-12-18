cmake_minimum_required(VERSION 3.15)
project(psychic_umbrella CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(stu_system
    main.cpp
    auth.cpp
    menu.cpp
    role.cpp
    storage.cpp
    logger.cpp
    user_service.cpp
    teacher_service.cpp
    admin_service.cpp
    notification.cpp
    batch_service.cpp
)

# MSVC 下按 UTF-8 读取源码，避免中文乱码/编译报错
if(MSVC)
    target_compile_options(stu_system PRIVATE /utf-8)
endif()

# Visual Studio 调试时的工作目录设为工程根目录，这样程序才能找到 data/ 文件夹
set_property(TARGET stu_system PROPERTY VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}")