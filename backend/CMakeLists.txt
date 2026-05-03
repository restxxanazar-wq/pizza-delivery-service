cmake_minimum_required(VERSION 3.10)
project(PizzaDeliveryServer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Додати вихідні файли
set(SOURCES
    src/main.cpp
    src/database.cpp
    src/routes.cpp
)

# Додати заголовні файли
set(HEADERS
    src/database.h
    src/routes.h
)

# Створити виконуваний файл
add_executable(pizza_server ${SOURCES} ${HEADERS})

# Лінкування SQLite3
find_package(SQLite3 REQUIRED)
target_link_libraries(pizza_server PRIVATE SQLite::SQLite3)

# Якщо використовується Crow
# add_subdirectory(crow)
# target_link_libraries(pizza_server PRIVATE crow_lib)

# Встановити прапори компіляції
if(MSVC)
    target_compile_options(pizza_server PRIVATE /W4)
else()
    target_compile_options(pizza_server PRIVATE -Wall -Wextra -Wpedantic)
endif()
