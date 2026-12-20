add_library(Task_WDT STATIC Task_WDT.c)
target_include_directories(Task_WDT PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(Task_WDT PUBLIC stm32cubemx)
