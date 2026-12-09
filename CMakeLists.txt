cmake_minimum_required(VERSION 3.16)
project(QtLearningRepo LANGUAGES CXX)

# 全局配置
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 统一定义可执行文件输出目录为 code/bin
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)

# 找 Qt6 基础模块（在顶层找一次，子目录直接用）
find_package(Qt6 REQUIRED COMPONENTS Widgets SerialPort SerialBus Sql Network PrintSupport Mqtt)

# 加入各个子目录（这就是你的“第1题”、“第2题”）
add_subdirectory(thread)

# 以后写了第二题，就在这里加一行：
add_subdirectory(modbus_rtu)
add_subdirectory(modbus_tcp)
add_subdirectory(mqtt)
add_subdirectory(qpainter)