# 1. 声明cmake所需版本
cmake_minimum_required(VERSION 3.1.3)
# 2. 设置工程项目名称（内部会生成一系列的内置变量）
project(test VERSION 1.0)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g -std=c++17")
# 4. 执行外部命令，生成临时代码文件: cal.pb.h cal.pb.cc

set(comm_dir ${CMAKE_CURRENT_SOURCE_DIR}/../../common)
set(data_dir ${CMAKE_CURRENT_SOURCE_DIR}/../../data)
set(proto_dir ${CMAKE_CURRENT_SOURCE_DIR}/../../proto)
set(odb_files ${data_dir}/data.h)
set(message_proto "${proto_dir}/message.proto")
set(message_pb_source "${CMAKE_CURRENT_BINARY_DIR}/message.pb.cc")
set(message_pb_header "${CMAKE_CURRENT_BINARY_DIR}/message.pb.h")
execute_process(
    COMMAND odb -d mysql --std c++17 --generate-query --generate-schema --profile boost/date-time ${odb_files}
    WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
)
add_custom_command(
    OUTPUT "${message_pb_source}" "${message_pb_header}"
    COMMAND protoc --experimental_allow_proto3_optional
        -I "${proto_dir}" "--cpp_out=${CMAKE_CURRENT_BINARY_DIR}" "${message_proto}"
    DEPENDS "${message_proto}"
    VERBATIM
)
# 3. 添加生成目标（可执行程序）
file(GLOB_RECURSE data_files ${comm_dir}/*.cc)
list(APPEND data_files ${data_dir}/data.cc ${data_dir}/video.cc)
add_executable(${PROJECT_NAME}
    ${data_files}
    test.cc
    "${CMAKE_CURRENT_BINARY_DIR}/data-odb.cxx"
    "${message_pb_source}"
    "${message_pb_header}"
)

# 5. 头文件路径设置
include_directories(${comm_dir})
include_directories(${data_dir})
include_directories(${CMAKE_CURRENT_BINARY_DIR})
# 6. 依赖检查（依赖库的查找以及链接选项的添加）
find_package(bite_scaffold REQUIRED)
# 7. 设置链接库
target_link_libraries(${PROJECT_NAME} PRIVATE bite_scaffold::bite_scaffold)
