cmake_minimum_required(VERSION 3.16)

# Thiết lập tên dự án
project(AudioStreamerApp)

# Cấu hình C++17
set(CMAKE_CXX_STANDARD 17)

# Tìm kiếm thư viện Qt6
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Multimedia Network)

# Thiết lập các file nguồn
set(SOURCES
    main.cpp
    MainWindow.cpp
    AudioRecorder.cpp
    StreamUploader.cpp
)

# Thêm các file header
set(HEADERS
    MainWindow.h
    AudioRecorder.h
    StreamUploader.h
)

# Các file UI
set(FORMS
    MainWindow.ui
)

# Sử dụng `qt6_wrap_ui` để biên dịch file `.ui` thành header
qt6_wrap_ui(UI_HEADERS ${FORMS})

# Tạo ứng dụng
add_executable(${PROJECT_NAME} ${SOURCES} ${UI_HEADERS})

# Liên kết với thư viện Qt6
target_link_libraries(${PROJECT_NAME} Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Multimedia Qt6::Network)

# Thêm cài đặt cho Qt6
set_target_properties(${PROJECT_NAME} PROPERTIES
    CXX_STANDARD 17
    AUTOMOC ON
    AUTOUIC ON
    AUTORCC ON
)
