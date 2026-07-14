cmake_minimum_required(VERSION 3.5)

project(ExaminationSystem VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# استبدلي المسار ده بالمسار الحقيقي عندك (مجلد الـ cmake جوه نسخة الـ Qt)
set(Qt6_DIR "C:/Qt/6.10.2/mingw_64/lib/cmake/Qt6") 

# البحث عن مكتبة Qt (تأكدي أن Qt مثبتة على جهازك)
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core Widgets)

add_executable(ExaminationSystem
    main.cpp
    AdminSystem/Admin.cpp
    ExamTakerSystem/Student.cpp
    ExamTakerSystem/Exam.cpp
    Models/Question.cpp
)

target_link_libraries(ExaminationSystem PRIVATE Qt${QT_VERSION_MAJOR}::Core Qt${QT_VERSION_MAJOR}::Widgets)