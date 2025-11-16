#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <random>
#include <fstream>

class ArrayGenerator{
public:
  std::vector<int> GenerateRandomArray(int size, int min, int max) {
    std::mt19937 mt;
    mt.seed(45218963);

    std::vector<int> arr(size);
    for (int i = 0; i < size; i++) {
      arr[i] = mt() % (max - min) + min;
    }
    return arr;
  }

  void ReverseSort(std::vector<int> &arr) {
    std::sort(arr.begin(), arr.end(), std::greater<int>());
  }

  void AlmostSort(std::vector<int> &arr) {
    std::sort(arr.begin(), arr.end());

    std::mt19937 mt;
    mt.seed(45218963);
    for (int _ = 0; _ < arr.size() / 1000; _++) {
      int i = mt() % arr.size(), j = mt() % arr.size();
      std::swap(arr[i], arr[j]);
    }
  }
};


class SortTester {
public:
  long long measureMergeSort(std::vector<int> &v, int l, int r) {
    long long total = 0;

    for (int t = 0; t < 8; t++) {
      std::vector<int> copy = v;

      auto start = std::chrono::high_resolution_clock::now();
      merge_sort(copy, l, r, 0);
      auto elapsed = std::chrono::high_resolution_clock::now() - start;

      long long usec = std::chrono::duration_cast<std::chrono::microseconds>(elapsed).count();
      total += usec;
    }

    return total / 8;
  }


  long long measureMergeInsertionSort(std::vector<int> &v, int l, int r, int limit) {
    long long total = 0;

    for (int t = 0; t < 8; t++) {
      std::vector<int> copy = v;

      auto start = std::chrono::high_resolution_clock::now();
      merge_sort(copy, l, r, limit);
      auto elapsed = std::chrono::high_resolution_clock::now() - start;

      long long usec = std::chrono::duration_cast<std::chrono::microseconds>(elapsed).count();
      total += usec;
    }

    return total / 8;
  }


private:
  void unification(std::vector<int>& v, int l, int r){
    std::vector<int> d(r - l);
    int i = 0;
    int lx = l, rx = (l + r) / 2;
    while(i < r - l){
      if (lx == (l + r) / 2){
        d[i] = v[rx];
        rx++;
      } else if( rx == r){
        d[i] = v[lx];
        lx++;
      } else {
        if (v[rx] < v[lx]){
          d[i] = v[rx];
          rx++;
        } else {
          d[i] = v[lx];
          lx++;
        }
      }
      i++;
    }
    for(int i = l; i < r; i++){
      v[i] = d[i - l];
    }
  }

  void insertion_sort(std::vector<int>& v, int l, int r){
    for(int i = l + 1; i < r; i++){
      int j = i-1;
      int x = v[i];
      while(j >= l && v[j] > x){
        v[j+1] = v[j];
        j--;
      }
      v[j+1] = x;
    }
  }

  void merge_sort(std::vector<int>& v, int l, int r, int limit){
    if (l + 1 == r) {
      return;
    }
    if(r - l <= limit){
      insertion_sort(v, l, r);
      return;
    }
    merge_sort(v, l, (l + r) / 2, limit);
    merge_sort(v, (l + r) / 2, r, limit);
    unification(v, l, r);
  }
};

int main() {
  std::ofstream fout("output1.csv");

  ArrayGenerator arr_gen = ArrayGenerator();

  std::vector<int> d = arr_gen.GenerateRandomArray(100000, 0, 6000);

  std::vector<int> reverseSortD = d;
  arr_gen.ReverseSort(reverseSortD);

  std::vector<int> almostSortD = d;
  arr_gen.AlmostSort(almostSortD);

  SortTester sort_tester = SortTester();

  for (int numberSteps = 500; numberSteps < 100000; numberSteps += 100) {
    auto copy = d, copy2 = reverseSortD, copy3 = almostSortD;
    fout << sort_tester.measureMergeSort(copy,0, numberSteps) << "," <<
      sort_tester.measureMergeSort(copy2, 0, numberSteps) << "," <<  sort_tester.measureMergeSort(copy3, 0, numberSteps) << "\n";
  }

  std::ofstream out("output2.csv");

  for (int numberSteps = 500; numberSteps < 100000; numberSteps += 100) {
    auto copy = d, copy2 = reverseSortD, copy3 = almostSortD;
    std::vector<int> limit = {5, 10, 20, 30, 50};
    for (auto l : limit) {
      out << sort_tester.measureMergeInsertionSort(copy,0, numberSteps, l) << ",";
      out << sort_tester.measureMergeInsertionSort(copy2,0, numberSteps, l) << ",";
      out << sort_tester.measureMergeInsertionSort(copy3,0, numberSteps, l);
      if (l != 50) {
        out << ',';
      }
    }
    out << "\n";
  }
}