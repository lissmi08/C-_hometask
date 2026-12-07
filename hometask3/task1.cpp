// команда best, показывает последнюю работу с максимальным score
// если журнал пуст выдает оишибку ParseError
// Пример ввода 
// add 1 2
// add 2 3
// add 5 7
// undo
// best
// stop 
// Ожидаемый вывод 
// 2 

#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <exception>
class LabError : public std::exception {};
class ParseError : public LabError {
    public:
        const char* what() const noexcept override {
            return "Unknown error or incorrect values";
        }
};

class RangeError : public LabError {
    public:
        const char* what() const noexcept override {
            return "score out of range";
        }
};

class StateError : public LabError {
    public:
        const char* what() const noexcept override {
            return "jurnal is empty";
        }
};
struct Node {
    public:
        int id;
        int score;
        Node (int user_id, int user_score) : id(user_id), score(user_score) {}
};
class Journal {
    public:
        std::vector<Node> data;
        void add(Node node) {
            if (node.score < 0 || node.score > 10) {
                throw RangeError();
            } else {
                data.push_back(node);
            }
        }
        void undo() {
            if (data.size() == 0) {
                throw StateError();
            } else {
                data.pop_back();
            }
        }
        void list() {
            if (data.size() == 0) {
                std::cout << "(empty)\n";
            } else {
                for (auto x : data) {
                    std::cout << x.id << ":" << x.score << " ";
                }
                std::cout << "\n";
            }
        }
        void best() {
            if (data.size() == 0) {
                throw ParseError();
            }
            Node ans = data[0];
            for (auto x : data) {
                if (ans.score <= x.score) {
                    ans = x;
                }
            }
            std::cout << ans.id << "\n";
        }
};

int main() {
    std::string s;
    Journal journal;
    while (std::getline(std::cin, s)) {
        if (s == "stop") {
            break;
        }
        std::istringstream input(s);
        std::string word;
        input >> word;
        try {
            if (word == "add") {
                    int a, b;
                    if (!(input >> a >> b)) {
                        throw ParseError();
                    }
                    journal.add(Node(a, b));
            }
            else if (word == "undo") {
                journal.undo();
            }
            else if (word == "list") {
                journal.list();  
            } else if (word == "best") {
                journal.best();
            }
            else {
                throw ParseError();
            }
        } catch (LabError& er) {
             std::cout << "error: " << er.what() << '\n';
            continue;
        }
    }
}