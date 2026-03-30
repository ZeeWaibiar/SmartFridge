cmake_minimum_required(VERSION 3.31)
project(SmartFridge)

set(CMAKE_CXX_STANDARD 23)

add_executable(SmartFridge main.cpp
        include/SmartFridge/grocery_basket.h
        include/SmartFridge/fridge.h
        include/SmartFridge/recipe.h
        src/grocery_basket.cpp
        include/SmartFridge/ingredients.h
        include/SmartFridge/utils.h
)