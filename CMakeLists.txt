cmake_minimum_required(VERSION 3.0.2)
project(optical_flow_navigation)
set(CMAKE_CXX_STANDARD 17)

set (OpenCV_DIR /home/nikita/Документы/opencv/build)

set(CMAKE_INCLUDE_CURRENT_DIR ON)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD_REQUIRED ON)



# находим необходимые пакеты для сборки
# компоненты ROS
find_package(catkin REQUIRED COMPONENTS
  sensor_msgs
  cv_bridge
  roscpp
  std_msgs
  image_transport)
find_package(
  Qt5 COMPONENTS Widgets Gui PrintSupport  REQUIRED 
)

include_directories(
  include
  QtGrapics2/h
  ${OpenCV_INCLUDE_DIRS}
  ${catkin_INCLUDE_DIRS}
)

# добавляем библиотеки для сборки
# библиотека систем управления
add_library(optical_flow_navigation_lib STATIC src/optical_flow_navigation.cpp)

# добавляем исполняемые файлы
# нода для запуска навигационной системы
# пример с полетом БЛА(взаимодействие с аппаратом, управление целевым положением)
add_executable(optical_flow_navigation_node src/visual_navigation_node.cpp)

add_executable(grapics_X_Y
  
  QtGrapics2/cpp/main.cpp
  QtGrapics2/cpp/mainwindow.cpp
  QtGrapics2/h/mainwindow.h
  QtGrapics2/cpp/mainwindow.ui
  QtGrapics2/cpp/qcustomplot.cpp
  QtGrapics2/h/qcustomplot.h
)
# set_target_properties(grapics_X_Y PROPERTIES AUTOMOC  False)
# libraris link for visual navigation system
target_link_libraries(optical_flow_navigation_node  optical_flow_navigation_lib ${OpenCV_LIBS} ${catkin_LIBRARIES})
target_link_libraries(grapics_X_Y  Qt5::Widgets Qt5::PrintSupport ${catkin_LIBRARIES})