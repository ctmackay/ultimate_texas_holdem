cmake_minimum_required(VERSION 3.6)
project(UltimateTexasHoldem)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -g")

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