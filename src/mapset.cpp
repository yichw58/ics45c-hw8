#include "mapset.hpp"
#include <iostream>
#include <algorithm>
#include <iterator>
#include <cctype>

using namespace std;

string to_lowercase(const string& str) {
    string result;
    transform(str.begin(), str.end(), back_inserter(result), [](unsigned char c) { return tolower(c);});
    return result;
}

set<string> load_stopwords(istream& stopwords) {
    set<string> S;
    transform(istream_iterator<string>(stopwords),istream_iterator<string>(), inserter(S, S.end()), to_lowercase);
    return S;

}

map<string, int> count_words(istream& document, const set<string>& stopwords) {
    map<string, int> M;
    for_each(istream_iterator<string>(document),istream_iterator<string>(), 
    [&](string word) {
            word = to_lowercase(word);
            if (stopwords.find(word) == stopwords.end()) {
                M[word]++;
            }
        });

    return M;
}

void output_word_counts(const map<string, int>& word_counts, ostream& output) {
    for (const auto& [word, count] : word_counts) {
    output << word << " " << count << '\n';
    }
}