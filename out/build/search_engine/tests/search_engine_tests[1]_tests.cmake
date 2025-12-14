add_test([=[sample_test_case.sample_test]=]  C:/develop/skillbox-projects/search_engine/out/build/search_engine/tests/search_engine_tests.exe [==[--gtest_filter=sample_test_case.sample_test]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[sample_test_case.sample_test]=]  PROPERTIES WORKING_DIRECTORY C:/develop/skillbox-projects/search_engine/out/build/search_engine/tests SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==])
set(  search_engine_tests_TESTS sample_test_case.sample_test)
