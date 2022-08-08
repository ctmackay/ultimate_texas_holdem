#include "random_util.h"

unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
std::default_random_engine engine(seed);

int generateRandomInteger(int min, int max, int multiple_of)
{
    std::uniform_int_distribution<int> distr(min, max);
    int value = std::round((distr(engine)) / multiple_of) * multiple_of;
    return value;
}

void testIfRandomNumberGeneratorIsWorking(int min_val, int max_val, int multiples_of, int num_iterations)
{
    int min = max_val + 1000;
    int max = min_val - 1;

    int n = num_iterations;
    int x = 0;
    for (int i = 0; i < n; i++)
    {
        int num = generateRandomInteger(min_val, max_val, multiples_of);
        x += num;
        if (num < min)
        {
            min = num;
        }
        if (num > max)
        {
            max = num;
        }
        std::cout << num << " ";
    }
    std::cout << std::endl
              << "avg" << x * 1.0 / n << " min " << min << " Max " << max << std::endl;
}

std::default_random_engine getRandomEngine(bool make_new)
{
    if (make_new)
    {
        unsigned seed = std::chrono::system_clock::now().time_since_epoch().count() + 1;
        return std::default_random_engine(seed);
    }
    return engine;
}
