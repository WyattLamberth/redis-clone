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
  size_t del(K key);
  Cache() = default;
  Cache(std::map<K, V> init_data) : data(std::move(init_data)) {}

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

// returns number of elem removed
// if key exists return size_t = 1
// key doesnt exist return size_t = 0
template <typename K, typename V> size_t Cache<K, V>::del(K key) {
  return data.erase(key);
}

auto test_start(const std::string test_name) {
  auto start_time = std::chrono::steady_clock::now();
  std::cout << "==========" << std::endl;
  std::cout << "Test: " << test_name << " Started" << std::endl;
  return start_time;
}

auto test_stop() {
  auto stop_time = std::chrono::steady_clock::now();
  std::cout << "Test Finished" << std::endl;
  std::cout << "==========" << std::endl;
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

// TODO Refactor to use assert
// TODO Refactor testing API
template <typename K, typename V> bool test_cache_set(K key, V value) {
  const std::string TEST_NAME = "Cache SET test";
  auto start = test_start(TEST_NAME);
  Cache<K, V> c;
  c.set(key, value);
  if (c.get(key) == value) {
    auto stop = test_stop();
    print_test_passed();
    print_elapsed_ms(elapsed_ms(start, stop));
    return true;
  } else {
    auto stop = test_stop();
    print_test_failed();
    print_elapsed_ms(elapsed_ms(start, stop));
    return false;
  }
}

// TODO Refactor to use assert
// TODO Refactor testing API
template <typename K, typename V> bool test_cache_get(K key, V value) {
  const std::string TEST_NAME = "Cache GET test";
  auto start = test_start(TEST_NAME);
  Cache<K, V> c({{key, value}});
  if (c.get(key) == value) {
    auto stop = test_stop();
    print_test_passed();
    print_elapsed_ms(elapsed_ms(start, stop));
    return true;
  } else {
    auto stop = test_stop();
    print_test_failed();
    print_elapsed_ms(elapsed_ms(start, stop));
    return false;
  }
}

// TODO Refactor testing API
template <typename K, typename V> void test_cache_del_key(K key, V value) {
  const std::string TEST_NAME = "Cache DEL test";
  auto start = test_start(TEST_NAME);
  Cache<K, V> c({{key, value}});
  assert(c.del(key) == 1); // 1 elem removed
  auto stop = test_stop();
  print_elapsed_ms(elapsed_ms(start, stop));
}

// V's type doesnt matter in this case
// only checking for a key that doesnt exist
template <typename K, typename V = int> void test_cache_del_no_key(K key) {
  const std::string TEST_NAME = "Cache DEL test";
  auto start = test_start(TEST_NAME);
  Cache<K, V> c;
  assert(c.del(key) == 0); // no elem removed
  auto stop = test_stop();
  print_elapsed_ms(elapsed_ms(start, stop));
}

int main() {
  const std::string test_key = "port";
  const int test_val = 8080;
  test_cache_set(test_key, test_val);
  test_cache_get(test_key, test_val);
  test_cache_del_key(test_key, test_val);
  test_cache_del_no_key(test_key);
  return 0;
}
