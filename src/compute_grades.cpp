#include "compute_grades.hpp"

#include <iostream>
#include <sstream>
#include <algorithm>
#include <iterator>
#include <numeric>
#include <cmath>
#include <iomanip>
#include <tuple>
#include <stdexcept>

using namespace std;

//STUDENT

void Student::validate() const {
    auto check_score = [](int score) {
        if (score < 0 || score > 100) {
            throw domain_error("Error: invalid percentage " + to_string(score));
        }
    };

    for_each(quiz.begin(), quiz.end(), check_score);
    for_each(hw.begin(), hw.end(), check_score);
    check_score(final_score);

}

void Student::compute_grade() {
    compute_quiz_avg();
    compute_hw_avg();
    compute_course_score();

    if (course_score >= 97) {
        course_grade = "A+";
    }
    else if (course_score >= 93) {
        course_grade = "A";
    }
    else if (course_score >= 90) {
        course_grade = "A-";
    }
    else if (course_score >= 87) {
        course_grade = "B+";
    }
    else if (course_score >= 83) {
        course_grade = "B";
    }
    else if (course_score >= 80) {
        course_grade = "B-";
    }
    else if (course_score >= 77) {
        course_grade = "C+";
    }
    else if (course_score >= 73) {
        course_grade = "C";
    }
    else if (course_score >= 70) {
        course_grade = "C-";
    }
    else if (course_score >= 67) {
        course_grade = "D+";
    }
    else if (course_score >= 63) {
        course_grade = "D";
    }
    else if (course_score >= 60) {
        course_grade = "D-";
    }
    else {
        course_grade = "F";
    }
}

void Student::compute_quiz_avg() {
    if (quiz.empty()) {
        quiz_avg = 0;
    }

    else if (quiz.size() == 1) {
        quiz_avg = quiz[0];
    }

    else {
        double sum = accumulate(quiz.begin(), quiz.end(), 0.0);
        int lowest = *min_element(quiz.begin(), quiz.end());
        quiz_avg = (sum - lowest) / (quiz.size() - 1);
    }
}

void Student::compute_hw_avg() {
    if (hw.empty()) {
        hw_avg = 0;
    }

    else {
        double sum = accumulate(hw.begin(), hw.end(), 0.0);
        hw_avg = sum / hw.size();
    }
}

void Student::compute_course_score() {
    course_score = round(0.3 * hw_avg + 0.4 * quiz_avg + 0.3 * final_score);
}

strong_ordering Student::operator<=>(const Student& other) const {
    return tie(last_name, first_name) <=> 
           tie(other.last_name, other.first_name);
}

bool Student::operator==(const Student& other) const {
    return last_name == other.last_name &&
           first_name == other.first_name;
}

istream& operator>>(istream& in, Student& s) {
    s = Student{};
    string line;

    while(getline(in,line) && !line.empty()){
        istringstream ss(line);
        string keyword;
        ss >> keyword;

        if (keyword == "Name") {
            ss >> s.first_name;
            getline(ss >> ws, s.last_name);
        }

        else if (keyword == "Quiz") {
            copy(istream_iterator<int>(ss), istream_iterator<int>(), back_inserter(s.quiz));
        }

        else if (keyword == "HW") {
            copy(istream_iterator<int>(ss), istream_iterator<int>(), back_inserter(s.hw));
        }

        else if (keyword == "Final") {
            ss >> s.final_score;
        }
    }

    return in;
}

ostream& operator<<(ostream& out, const Student& s) {
    out << left << setw(8) << "Name:" << s.first_name << " " << s.last_name << '\n';
    out << setw(8) << "HW Ave:" << s.hw_avg << '\n';
    out << setw(8) << "QZ Ave:" << s.quiz_avg << '\n';
    out << setw(8) << "Final:" << s.final_score << '\n';
    out << setw(8) << "Total:" << s.course_score << '\n';
    out << setw(8) << "Grade:" << s.course_grade << '\n';
    out << '\n';

    return out;
}

//GRADEBOOK

void Gradebook::compute_grades() {
    for_each(students.begin(), students.end(), [](Student& s) {
        s.compute_grade();
    });
}

void Gradebook::sort() {
    std::sort(students.begin(), students.end());
}

void Gradebook::validate() const {
    for_each(students.begin(), students.end(), [](const Student& s) {
        s.validate();
    });
}

istream& operator>>(istream& in, Gradebook& b) {
    b.students.clear();
    Student s;

    while (in >> s) {
        b.students.push_back(s);
    }

    return in;
}

ostream& operator<<(ostream& out, const Gradebook& b) {
    copy(b.students.begin(), b.students.end(),
         ostream_iterator<Student>(out));

    return out;
}