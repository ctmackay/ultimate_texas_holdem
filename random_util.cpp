#include "random_util.h"

namespace {
std::mt19937 deal_rng(std::random_device{}());
std::mt19937 policy_rng(std::random_device{}());
}

void seedRandom(unsigned seed)
{
    deal_rng.seed(seed);
    policy_rng.seed(seed ^ 0x9e3779b9u);
}

std::mt19937& dealEngine() { return deal_rng; }

int generateRandomInteger(int min, int max, int multiple_of)
{
    if (min < 0 || multiple_of <= 0 || max < min)
        throw std::invalid_argument("Invalid wager range");
    const int first = min / multiple_of + (min % multiple_of != 0);
    const int last = max / multiple_of;
    if (first > last) throw std::invalid_argument("No legal wager in range");
    return std::uniform_int_distribution<int>(first, last)(policy_rng) * multiple_of;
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
