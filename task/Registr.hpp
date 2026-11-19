#include <vector>
#include "Errors.hpp"
#include <ostream>

class InventoryItem;
std::ostream& operator<<(std::ostream& out, InventoryItem& item);

template<typename T, int Cap>
class Register {
    public:
        std::vector<T> arr;
        void add(T element) {
            if (arr.size() >=  Cap) {
                throw DataError("to much");
            } else {
                arr.push_back(element);
            }
        }
        int size() {
            return arr.size();
        }
        T operator[](int a) {
            return arr[a];
        }
        void print(std::ostream& out) {
            for (int i = 0; i < size(); i++) {
                out << arr[i] << '\n';
            }
        }

};


template<>
inline void Register<InventoryItem*, 100>::print(std::ostream& out) {
    for (int i = 0; i < size(); i++) {
        out << *arr[i] << '\n';
    }
}
template <typename T, int Cap>
std::ostream& operator<<(std::ostream& out, Register<T, Cap>& reg) {
    reg.print(out);
    return out;
}
