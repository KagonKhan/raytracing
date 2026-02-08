find_package(spdlog REQUIRED)

find_package(glm REQUIRED)

add_executable (YARR
    YARR.cpp

    App/app.cpp
    
    Renderer/renderer.hpp
    Renderer/renderer.cpp
    Renderer/image.cpp

    Entities/camera.hpp
    Entities/ray.hpp
)

target_link_libraries(YARR
    PRIVATE imgui_bindings
    PRIVATE spdlog::spdlog
    PRIVATE glm::glm
)

target_include_directories(YARR
  PRIVATE .
)

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET YARR PROPERTY CXX_STANDARD 20)
endif()


