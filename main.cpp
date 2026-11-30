#include <cassert>
#include <chrono>
#include <iostream>
#include <map>
#include <string>
#include <vector>

template <typename K, typename V> struct Cache {
  std::map<K, V> data;
  unsigned int hit_counter = 0;
  void set(K key, V value);
  V get(K key);
  V del(K key);

  void print_cache_hit() { std::cout << "Cache hit!" << std::endl; }
  void print_cache_miss() { std::cout << "Cache miss!" << std::endl; }
};

template <typename K, typename V> void Cache<K, V>::set(K key, V value) {
  data[key] = value;
}

template <typename K, typename V> V Cache<K, V>::get(K key) {
  V empty;
  if (data[key]) {
    hit_counter++;
    print_cache_hit();
    return data[key];
  } else {
    print_cache_miss();
    return empty;
  }
}

template <typename K, typename V> V Cache<K, V>::del(K key) {
  V empty;
  if (data[key])
    return data.erase(key);
  else
    empty;
}

auto test_start() {
  auto start_time = std::chrono::steady_clock::now();
  std::cout << "Test Started" << std::endl;
  return start_time;
}

auto test_stop() {
  auto stop_time = std::chrono::steady_clock::now();
  std::cout << "Test Started" << std::endl;
  return stop_time;
}

double elapsed_ms(std::chrono::steady_clock::time_point start,
                  std::chrono::steady_clock::time_point stop) {
  return std::chrono::duration<double, std::milli>(stop - start).count();
}

void print_elapsed_ms(double ms) {
  std::cout << "Elapsed time: " << ms << "ms" << std::endl;
}

void print_test_name(const std::string NAME) { std::cout << NAME << std::endl; }
void print_test_passed() { std::cout << "Test Passed!" << std::endl; }
void print_test_failed() { std::cout << "Test Failed!" << std::endl; }

template <typename K, typename V> bool test_cache_set(K key, V value) {
  const std::string TEST_NAME = "Cache set test";
  auto start = test_start();
  print_test_name(TEST_NAME);
  Cache<K, V> c;
  c.set(key, value);
  if (c.get(key) == value) {
    std::cout << "Test Passed!";
    auto stop = test_stop();
    print_elapsed_ms(elapsed_ms(start, stop));
    return true;
  } else {
    auto stop = test_stop();
    print_elapsed_ms(elapsed_ms(start, stop));
    return false;
  }
}

int main() {
  test_cache_set(01, 02);
  return 0;
}
