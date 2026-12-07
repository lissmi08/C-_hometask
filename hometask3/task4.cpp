//добавил свою команду more_than она оставляет только заявки у которых priority больше либо равно k

#include <algorithm>
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <functional>
class Request {
    public:
        int id;
        int course;
        int priority;
        Request(int user_id, int user_course, int user_priority) : id(user_id), course(user_course), priority(user_priority) {}
         friend std::ostream& operator<<(std::ostream& out, Request& r) {
            out << r.id << ":" << r.course << ":" << r.priority;
            return out;
        }
};
class Filter {
    int c;
    public:
        Filter (int user_c) : c(user_c) {}
        bool operator()(Request& x) {
            return c != x.course;
        }
};

int main() {
    std::vector<Request> arr;
    std::string s;
    while(std::getline(std::cin, s)) {
        if (s == "quit") {
            break;
        }
        std::string word;
        std::istringstream input(s);
        input >> word;
        if (word == "add") {
            int a, b, c;
            input >> a >> b >> c;
            arr.push_back(Request(a, b, c));
        } else if (word == "print") {
            if (arr.size() == 0) {
                std::cout << "(empty)\n";
            } else {
                for (auto x : arr) {
                    std::cout << x << " ";
                }
                std::cout << "\n";
            }
        } else if ( word == "filter_course"){
            int c;
            input >> c;
            Filter filt(c);
            std::erase_if(arr, filt);
        } else if (word == "sort_priority") {
            auto cmp = [](Request& a, Request& b) {
                return a.priority > b.priority;
            };
            std::sort(arr.begin(), arr.end(), cmp);
        } else if (word == "more_than") {
            int k;
            input >> k;
            std::function<bool(Request&)> hlp = [k](Request& x) {
                return x.priority < k;
            };
            std::erase_if(arr, hlp);
        }  else {
            std::cout << "error\n";
        }
    }
}