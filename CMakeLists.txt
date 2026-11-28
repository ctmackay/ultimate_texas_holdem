cmake_minimum_required(VERSION 3.6)
project(UltimateTexasHoldem)

set(CMAKE_CXX_STANDARD 17)
if(MSVC)
    add_compile_options(/W3 /permissive-)
else()
    add_compile_options(-Wall)
endif()

set(TARGET main)
set(SRC_FILES
    main.cpp
    game.cpp
    players.cpp
    card.cpp
    round_state.cpp
    strategy.cpp
    eval.cpp
    round.cpp
    random_util.cpp
    OMPEval/omp/HandEvaluator.cpp
)

add_executable(${TARGET} ${SRC_FILES})
include(CTest)
if(BUILD_TESTING)
    add_executable(settlement_test tests/settlement_test.cpp eval.cpp card.cpp strategy.cpp
                   random_util.cpp OMPEval/omp/HandEvaluator.cpp)
    add_test(NAME settlement COMMAND settlement_test)
endif()

option(UTH_BUILD_PYTHON "Build the native RL environment" OFF)
if(UTH_BUILD_PYTHON)
    find_package(pybind11 CONFIG REQUIRED)
    pybind11_add_module(uth_native rl/bindings.cpp round.cpp round_state.cpp players.cpp
                        strategy.cpp card.cpp eval.cpp random_util.cpp OMPEval/omp/HandEvaluator.cpp)
    target_include_directories(uth_native PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
endif()
