#include "process_numbers.hpp"
#include <iostream>
#include <vector>
#include <algorithm>
#include <iterator>

using namespace std;

void split_odd_even(istream& numbers, ostream& odds, ostream& evens) {
    vector<int> V;
    copy(istream_iterator<int>(numbers), istream_iterator<int>(), back_inserter(V));
    sort(V.begin(), V.end());
    copy_if(V.begin(), V.end(), ostream_iterator<int>(odds, " "), [](int n) { return n % 2 != 0; });
    odds << '\n';
    copy_if(V.begin(), V.end(), ostream_iterator<int>(evens, "\n"), [](int n) { return n % 2 == 0; });
}