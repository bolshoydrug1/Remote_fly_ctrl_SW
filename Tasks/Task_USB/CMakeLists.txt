add_library(Task_USB STATIC Task_USB.c)
target_include_directories(Task_USB PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_include_directories(Task_USB PRIVATE ../../Components/TimeUs)
target_link_libraries(Task_USB PUBLIC stm32cubemx fly_ctrl_protocol PRIVATE Task_WDT)
