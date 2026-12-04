cmake_minimum_required(VERSION 3.10)
project(starscourge-db C)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(main main.c)
add_executable(rnd rnd.c)

if(MSVC)
   target_compile_options(main PRIVATE
      /fsanitize=address
      /Oy-   
      /Zi    
   )

   target_link_options(main PRIVATE
      /DEBUG           
      /INCREMENTAL:NO  
   )
   
   target_compile_options(rnd PRIVATE
      /fsanitize=address
      /Oy-   
      /Zi    
   )

   target_link_options(rnd PRIVATE
      /DEBUG           
      /INCREMENTAL:NO  
   )

    set(UNIVERSAL_COLLAPSE "$ENV{USERPROFILE}/dev/bin")
    target_link_directories(main PRIVATE "${UNIVERSAL_COLLAPSE}/lib")
else()
    target_compile_options(main PRIVATE
        -fsanitize=address
        -fno-omit-frame-pointer
        -g
    )
    
    target_link_options(main PRIVATE
        -fsanitize=address
    )
endif()

target_link_libraries(main PRIVATE auxlib)
target_link_libraries(main PRIVATE glintstone)

add_subdirectory(lib)
