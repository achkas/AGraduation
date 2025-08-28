cmake_minimum_required (VERSION 3.20)
project(CMGraduation)

# Стандарт C++
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


# Минимальная версия Windows
add_compile_definitions(_WIN32_WINNT=0x0601)

# Пути
set(SRC_DIR "${CMAKE_SOURCE_DIR}/src")
set(LIBS_DIR "${CMAKE_SOURCE_DIR}/libs")


# Альтернативные пути к библиотекам
#set(EXT_OPENSSL_DIR "C:/openssl-3.4.2")
#set(EXT_BOOST_DIR "C:/boost_1_89_0")

# Автоматический поиск исходников
file(GLOB_RECURSE SOURCES "${SRC_DIR}/*.cpp")
file(GLOB_RECURSE HEADERS "${SRC_DIR}/*.h")

# Цель
add_executable(CMGraduation ${SOURCES} ${HEADERS})

# Подавление предупреждений
if(POLICY CMP0144)
    cmake_policy(SET CMP0144 NEW)
endif()

# Подключение libpqxx
add_subdirectory ("C:/libpqxx-7.10.1" libpqxx-BUILD)
target_link_libraries(CMGraduation PRIVATE pqxx)

# Подключение Boost
find_package(Boost REQUIRED COMPONENTS system locale)

if (Boost_FOUND)
target_link_libraries(CMGraduation PRIVATE 
    Boost::system 
    Boost::locale   
)

else()
    message(FATAL_ERROR "Boost not found!")
endif()

# Подключение OpenSSL
find_package(OpenSSL REQUIRED)

if (OpenSSL_FOUND)
    target_include_directories(CMGraduation PRIVATE ${OPENSSL_INCLUDE_DIR})
    target_link_libraries(CMGraduation PRIVATE ${OPENSSL_LIBRARIES})
    
else()
    message(FATAL_ERROR "OpenSSL not found!")    
endif()

# Копируем Config
set(CONFIG_FILE "${CMAKE_SOURCE_DIR}/Config.ini")
set(HTML_FILE "${CMAKE_SOURCE_DIR}/search_form.html")

add_custom_command(
    TARGET CMGraduation POST_BUILD                            
    COMMAND ${CMAKE_COMMAND} -E copy_if_different                   
        ${CONFIG_FILE} $<TARGET_FILE_DIR:CMGraduation>                       
)

add_custom_command(
    TARGET CMGraduation POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_SOURCE_DIR}/search_form.html"
        "$<TARGET_FILE_DIR:CMGraduation>"    
)

# Вывод путей для отладки
message(STATUS "Found Boost: ${Boost_VERSION}")
message(STATUS "Boost Include Dir: ${Boost_INCLUDE_DIRS}")
message(STATUS "Boost Library Dir: ${BOOST_LIBRARYDIR}")

message(STATUS "Found OpenSSL: ${OPENSSL_VERSION}")
message(STATUS "OpenSSL Include Dir: ${OPENSSL_INCLUDE_DIR}")
message(STATUS "OpenSSL Libraries: ${OPENSSL_LIBRARIES}")

message(STATUS "Libpqxx Library Dir: ${LIBS_DIR}/libpqxx-7.10.1")