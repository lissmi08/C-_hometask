//я добавил свой метод change_second он принимает значение нужного типа и меняет 2 параметр
// я сделал ограничения, шаблонного класса, чтобы типы былм сравнивыми и выводимыми, например 
// у меня ограничен вектор, так как его нельзя вывести по умолчанию
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <concepts>
#include <algorithm>
template <typename T>
concept can_print = requires(std::ostream& out, T& exp) {
    out << exp;
};
template <typename T>
concept can_equal = requires(T& a, T&b) {
    { a == b } -> std::convertible_to<bool>;
};


template <typename T, typename U>
requires can_print<T> && can_print<U> && can_equal<T> && can_equal<U>
class Pair {
    public:
        T first;
        U second;
        Pair (T user_first, U user_second) : first(user_first), second(user_second) {}
        bool operator==(Pair& x) const {
            return x.first == first && x.second == second;
        }
        friend std::ostream& operator<<(std::ostream& out, Pair& pr) {
            out << "(" << pr.first << ", " << pr.second << ")";
            return out;
        }
        void change_second (U new_second) {
            second = new_second;
        }
};


int main() {
    std::vector<Pair<std::string, int>> room;
    std::vector<Pair<int, std::string>> course;
    Pair<std::string, int> primer = Pair(std::string("smile"), 10);
    primer.change_second(12);
    std::string s = "";
    while (std::getline(std::cin, s)) {
        std::istringstream input(s);
        std::string word1, word2;
        if (!(input >> word1)) {
            std::cout << "error\n";
            continue;
        }
        if (word1 == "quit") {
            break;
        }
        if (!(input >> word2)) {
            std::cout << "error\n";
            continue;
        }
        if (word1 == "put" && word2 == "room") {
            std::string name;
            int aud;
            if (!(input >> name >> aud)) {
                std::cout << "error\n";
                continue;
            }
            room.push_back(Pair(name, aud));
        } else if (word1 == "put" && word2 == "course") {
            int slot;
            std::string title;
            if (!(input >> slot >> title)) {
                std::cout << "error\n";
                continue;
            }
            course.push_back(Pair(slot, title));
        } else if (word1 == "print") {
            if (word2 == "room") {
                for (auto x : room) {
                    std::cout << x << " ";
                }
                std::cout << "\n";
            } else if (word2 == "course") {
                 for (auto x : course) {
                    std::cout << x << " ";
                }
                std::cout << "\n";
            } else {
                std::cout << "error\n";
                continue;
            }
        } else if (word1 == "eq") {
            if (word2 == "room") {
                int i, j;
                if (!(input >> i >> j)) {
                    std::cout << "error\n";
                    continue;
                }
                int n = room.size();
                if (std::max(i, j) >= n || std::min(i, j) < 0) {
                    std::cout << "error\n";
                    continue;
                }
                if (room[i] == room[j]) {
                    std::cout << "equal\n";
                } else {
                    std::cout << "not equal\n";
                }
            } else if (word2 == "course") {
                int i, j;
                if (!(input >> i >> j)) {
                    std::cout << "error\n";
                    continue;
                }
                int n = course.size();
                if (std::max(i, j) >= n || std::min(i, j) < 0) {
                    std::cout << "error\n";
                    continue;
                }
                if (course[i] == course[j]) {
                    std::cout << "equal\n";
                } else {
                    std::cout << "not equal\n";
                }
            } else {
                std::cout << "error\n";
            }
        } else if (word1 =="find" && word2 == "room") {
            std::string name;
            if (!(input >> name)) {
                std::cout << "error\n";
                continue;
            }
            int flag = 1;
            for (auto x : room) {
                if (x.first == name) {
                    std::cout << x << "\n";
                    flag = false;
                    break;
                }
            }
            if (flag) {
                std::cout << "error\n";
            }
        } else {
            std::cout << "error\n";
        }
    }
}