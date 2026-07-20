

add_executable( BuildTest

"build_test.cpp"

)



target_link_libraries(BuildTest PRIVATE

    imperfecta::imperfecta
)