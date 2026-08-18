cmake_minimum_required(VERSION 3.19)
project(CPUViewer LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Gui Widgets Sql Charts)

qt_standard_project_setup()

qt_add_executable(CPUViewer
    WIN32 MACOSX_BUNDLE
    src/main.cpp

    src/application/MainWindow.cpp
    src/application/MainWindow.h
    src/application/MainWindow.ui

    src/acquisition/IDataSource.h
    src/acquisition/AcquisitionManager.h
    src/acquisition/AcquisitionManager.cpp

    src/datasources/CpuDataSource.h
    src/datasources/CpuDataSource.cpp
    src/datasources/MemoryDataSource.h
    src/datasources/MemoryDataSource.cpp
    src/datasources/DiskDataSource.h
    src/datasources/DiskDataSource.cpp

    src/database/Database.h
    src/database/Database.cpp

    src/models/Experiment.h
    src/models/Experiment.cpp
    src/models/Measurement.h

    src/visualization/ChartWidget.h
    src/visualization/ChartWidget.cpp
    src/database/MeasurementRespository.h
    src/database/MeasurementRespository.cpp
)

target_link_libraries(CPUViewer
    PRIVATE
        Qt::Core
        Qt::Gui
        Qt::Widgets
        Qt::Sql
        Qt::Charts
)

target_include_directories(CPUViewer PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/acquisition
    ${CMAKE_CURRENT_SOURCE_DIR}/src/application
    ${CMAKE_CURRENT_SOURCE_DIR}/src/database
    ${CMAKE_CURRENT_SOURCE_DIR}/src/datasources
    ${CMAKE_CURRENT_SOURCE_DIR}/src/models
    ${CMAKE_CURRENT_SOURCE_DIR}/src/visualization
    ${CMAKE_CURRENT_SOURCE_DIR}/ui
)

install(TARGETS CPUViewer
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET CPUViewer
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
