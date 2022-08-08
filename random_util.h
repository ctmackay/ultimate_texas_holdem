#pragma once
#include <algorithm>
#include <random>
#include <chrono>
#include <iostream>

int generateRandomInteger(int min, int max, int multiple_of);
void testIfRandomNumberGeneratorIsWorking(int min_val, int max_val, int multiples_of, int num_iterations);
std::default_random_engine getRandomEngine(bool make_new);