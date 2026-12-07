// copy and swap и mobe and swap внутри класса, используются при написании оператора присваивания копированием, и перемещением
//move a a при этой команде я вызваю оператор = на перемещение создается временный хелп, туда передаются значения a, в этотм момент а зануляем,
//после происходит swap и в а снова попадают его значения их hlp а для hlp вызываем декструктор

#include <iostream>
#include <utility>
#include <sstream>
#include <string>
class Draft {
    public: 
        char* data;
        std::size_t size;
        std::size_t capacity;
        Draft() : data(nullptr), size(0), capacity(0) {}
        Draft(Draft& other) : size(other.size), capacity(other.capacity) {
            data = new char[capacity];
            for (std::size_t  i = 0; i < capacity; i++) {
                data[i] = other.data[i];
            }
        }
        Draft(Draft&& other) : data(std::move(other.data)), size(other.size), capacity(other.capacity) {
            other.data = nullptr;
            other.size = 0;
            other.capacity = 0;
        }
        ~Draft() {
            delete[] data;
        }
        void swap(Draft& other) {
            std::swap(data, other.data);
            std::swap(size, other.size);
            std::swap(capacity, other.capacity);
        }
        Draft& operator=(Draft& other) {
            Draft hlp(other);
            swap(hlp);
            return *this;
        }
        Draft& operator=(Draft&& other) {
            Draft hlp(std::move(other));
            swap(hlp);
            return  *this;
        }
        void append(const char* s) {
            int sz = 0;
            while (s[sz] != '\0') {
                sz++;
            }
            if (size + sz + 1 <= capacity) {
                for (std::size_t i = size; i < size + sz + 1; i++) {
                    data[i] = s[i - size];
                }
                size = size + sz;
            } else {
                char* nw = new char[sz + size + 1];
                for (std::size_t i = 0; i < size; i++) {
                    nw[i] = data[i];
                }
                for (std::size_t i = size; i < sz + size + 1; i++) {
                    nw[i] = s[i - size];
                }
                delete[] data;
                data = nw;
                size = size + sz;
                capacity = size + 1;
            }
        }
        void append(std::string& s) {
            std::size_t sz = s.size();
            if (size + sz + 1 <= capacity) {
                for (std::size_t i = size; i < size + sz; i++) {
                    data[i] = s[i - size];
                }
                size = size + sz;
                data[size] = '\0';
            } else {
                char* nw = new char[sz + size + 1];
                for (std::size_t i = 0; i < size; i++) {
                    nw[i] = data[i];
                }
                for (std::size_t i = size; i < sz + size; i++) {
                    nw[i] = s[i - size];
                }
                delete[] data;
                data = nw;
                size = size + sz;
                capacity = size + 1;
                data[size] = '\0';
            }
        }
        void clear() {
            delete[] data;
            data = nullptr;
            size = 0;
            capacity = 0;
        }

        friend std::ostream& operator<<(std::ostream& out, Draft& x) {
            if (x.size == 0) {
                out << "(empty)";
            } else {
                for (std::size_t i = 0; i < x.size; i++) {
                    out << x.data[i];
                }
            }
            return out;
        }       
};

int main() {
    Draft a, b;
    std::string word1, word2, word3;
    while (std::cin >> word1) {
        if (word1 == "quit") {
            break;
        }
        std::cin >> word2;
        if (word1 == "new") {
            if (word2 == "a") {
                a.clear();
            } else {
                b.clear();    
            }
        } else if (word1 == "append") {
            std::cin >> word3;
            if (word2 == "a") {
                a.append(word3);
            } else {
                b.append(word3);
            }
        } else if (word1 == "show") {
            if (word2 == "a") {
                std::cout << a << "\n";
            } else {
                std::cout << b << "\n";
            }
        } else if (word1 == "copy") {
            std::cin >> word3;
            if (word2 == "a" && word3 == "a") {
                a = a;
            } else if (word2 == "a" && word3 == "b") {
                a = b;
            } else if (word2 == "b" && word3 == "a") {
                b = a;
            } else {
                b = b;
            }
        } else if (word1 == "move") {
            std::cin >> word3;
            if (word2 == "a" && word3 == "a") {
                a = std::move(a);
            } else if (word2 == "a" && word3 == "b") {
                a = std::move(b);
            } else if (word2 == "b" && word3 == "a") {
                b = std::move(a);
            } else {
                b = std::move(b);
            }
        }
    }
}