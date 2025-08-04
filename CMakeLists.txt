cmake_minimum_required(VERSION 3.19)
project(process_img LANGUAGES CXX)

# خواندن مسیر OpenCV از فایل متنی
file(READ "${CMAKE_SOURCE_DIR}/opencv_path.txt" OPENCV_PATH_RAW)
string(STRIP "${OPENCV_PATH_RAW}" OPENCV_PATH)
set(OpenCV_DIR "${OPENCV_PATH}")

# پیدا کردن OpenCV
find_package(OpenCV REQUIRED)

# پیدا کردن Qt6 با کامپوننت‌های Core و Widgets (یکبار کافیست)
find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

# تنظیمات پایه پروژه Qt
qt_standard_project_setup()

# تعریف executable و فایل‌های پروژه
qt_add_executable(process_img
    WIN32 MACOSX_BUNDLE
    main.cpp
    process_image.h process_image.cpp
    yolodetector.h yolodetector.cpp
)

# لینک کردن کتابخانه‌ها
target_link_libraries(process_img
    PRIVATE
        Qt6::Core
        Qt6::Widgets
        ${OpenCV_LIBS}
)

# تنظیم مسیر نصب برنامه
include(GNUInstallDirs)
install(TARGETS process_img
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

# تولید اسکریپت deploy برای نصب راحت برنامه Qt
qt_generate_deploy_app_script(
    TARGET process_img
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})

