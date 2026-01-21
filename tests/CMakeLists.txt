find_package(cmocka REQUIRED)

cmocka_add_tests(valiant-tests request.c)
target_link_libraries(valiant-tests PRIVATE valiant-objects)
