#include <iostream>
#include <algorithm>
#include <set>
#include <clocale>
#include <vector>
#include <unordered_map>
#include <random>
#include <iterator>

using namespace std;

const int SET_SIZE = 30;
const int LOWER_GENERATION_LIMIT = 1;
const int UPPER_GENERATION_LIMIT = 50;
const int TEST_SIZE = 1000;
const int TEST_UPPER_GENERATION_LIMIT = 500;
const int FIBONACCI_COUNT = 15;

// общие вспомогательные функции
template <typename Container>
void generateContainer(Container& container, mt19937& engine, int low, int up, int size);
template <typename Type>
void printContainer(const Type& container);
bool isPrime(int a);
bool isPrime(int a, int& operations);

// отдельные функции под каждую часть задания
void runBasicPart(mt19937& engine);
void runCachingDemo(mt19937& engine);
void runFibonacciDemo(mt19937& engine);


int main()
{
    setlocale(LC_ALL, "Russian");

    random_device r;
    mt19937 engine(r());
    runBasicPart(engine);
    runCachingDemo(engine);
    runFibonacciDemo(engine);
    
    
    
    return 0;
}


void runBasicPart(mt19937& engine) {
    set<int> unique_integers1;
    set<int> unique_integers2;
    set<int> united_unique_integers;

    const vector<int> target_values = { 10, 15, 20 };

    generateContainer(unique_integers1, engine, LOWER_GENERATION_LIMIT, UPPER_GENERATION_LIMIT, SET_SIZE);
    generateContainer(unique_integers2, engine, LOWER_GENERATION_LIMIT, UPPER_GENERATION_LIMIT, SET_SIZE);

    cout << "Базовая часть\n";
    cout << "Первое множество:  ";
    printContainer(unique_integers1);
    cout << "Второе множество:  ";
    printContainer(unique_integers2);
    cout << "Вектор: ";
    printContainer(target_values);

    const bool is_subset = includes(
        unique_integers1.begin(), unique_integers1.end(),
        target_values.begin(), target_values.end()
    );
    cout << (is_subset ? "\ntarget_values входит в unique_integers1" : "\ntarget_values не входит в unique_integers1") << endl;

    const auto removed_count = erase_if(unique_integers1, [](int x) {
        return !isPrime(x);
        });
    cout << "\nиз unique_integers1 удалено " << removed_count << " чисел" << endl;
    cout << "итоговое множество:  ";
    printContainer(unique_integers1);

    set_union(
        unique_integers1.begin(), unique_integers1.end(),
        unique_integers2.begin(), unique_integers2.end(),
        inserter(united_unique_integers, united_unique_integers.begin())
    );
    cout << "\nОбъединенное множество: ";
    printContainer(united_unique_integers);
}


void runCachingDemo(mt19937& engine) {
    cout << "\n\nПроверка кэша\n";

    int ops_no_cache = 0;
    int ops_with_cache = 0;

    unordered_map<int, bool> cache;
    vector<int> target_values_t1;
    generateContainer(target_values_t1, engine, LOWER_GENERATION_LIMIT, TEST_UPPER_GENERATION_LIMIT, TEST_SIZE);

    vector<int> target_values_t2 = target_values_t1;

    cout << "Первый вектор и второй вектор размером: " << TEST_SIZE << endl;


    auto cache_prime_number = [&ops_with_cache, &cache](int x) {
        const auto found = cache.find(x);
        if (found != cache.end()) return found->second;

        const bool result = isPrime(x, ops_with_cache);
        cache[x] = result;
        return result;
        };

    erase_if(target_values_t1, [&ops_no_cache](int x) {return !isPrime(x, ops_no_cache); });
    erase_if(target_values_t2, [&cache_prime_number](int x) { return !cache_prime_number(x); });

    cout << "Без кэша" << "(операций: " << ops_no_cache << "). ";
    cout << "С кэшем" << "(операций: " << ops_with_cache << "). \n";
    cout << (target_values_t1 == target_values_t2 ? "в конечном итоге массивы одинаковы\n" : "ошибка\n");
    cout << "размер векторов: " << target_values_t1.size() << endl;

}


void runFibonacciDemo(mt19937& engine) {
    cout << "\n\nГенератор чисел Фибоначчи\n";

    int prev = 0;
    int curr = 1;
    vector<int> fibonacci_numbers;

    auto fibonacci_generator = [&engine, &prev, &curr]() {
        (void)engine;
        const int result = prev;
        const int next = prev + curr;
        prev = curr;
        curr = next;
        return result;
        };

    generate_n(back_inserter(fibonacci_numbers), FIBONACCI_COUNT, fibonacci_generator);

    cout << "Первые " << FIBONACCI_COUNT << " чисел Фибоначчи: ";
    printContainer(fibonacci_numbers);
}

template <typename Container>
void generateContainer(Container& container, mt19937& engine, int low, int up, int size) {
    using T = typename Container::value_type;
    uniform_int_distribution<T> ind(low, up);

    auto it = inserter(container, container.end());

    while (container.size() < size) {
        *it = ind(engine);
    }
}

template <typename Type>
void printContainer(const Type& container) {
    for (auto el : container) {
        cout << el << ", ";
    }
    cout << endl;
}

bool isPrime(int a) {
    if (a < 2) return false;
    for (int i = 2; i * i <= a; i++) {
        if (a % i == 0) return false;
    }

    
    return true;
}

bool isPrime(int a, int& operations) {
    if (a < 2) return false;
    for (int i = 2; i * i <= a; i++) {
        operations++;
        if (a % i == 0) return false;
    }


    return true;
}