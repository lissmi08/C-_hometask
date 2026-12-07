//я добавил метолд rename он меняет имя ресурса, причем глобально а не локально внутри стража
// ресурс в моем случае это просто имя 
// при аварийном выходе сначало бросается текст из деструктора, а затем уже информация про текст ошибки 

#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>

class PrinterGuard {
    public:
        std::string& name;
        inline static int flag = 0;
        PrinterGuard(std::string& resurse) : name(resurse) {
            if (flag != 0) {
                throw std::runtime_error("resourse Busy");
            }
            flag += 1;
            std::cout << "acquired " << name << "\n";
        }
        ~PrinterGuard() {
            flag--;
            std::cout << "released " << name << "\n";
        }
        PrinterGuard(PrinterGuard&) = delete;
        PrinterGuard& operator=(PrinterGuard&) = delete;
        PrinterGuard& operator=(PrinterGuard&&) = delete;
        void use() {
            if (flag == 1) {
                std::cout << "using " << name << "\n";
            } else {
                throw std::runtime_error("resource is not busy");
            }
        }
        void rename(std::string new_name) {
            name = new_name;
        }
};

int main() {
    std::string name = "elisey";
    {
        auto guard = PrinterGuard(name);
        guard.use();
        guard.rename("Dinar");
    }
    if (PrinterGuard::flag == 0) {
        std::cout << "free\n";
    } else {
        std::cout << "busy\n";
    }
    try {
        auto guard = PrinterGuard(name);
        throw std::runtime_error("problem");
    } catch( std::exception& er ){
        std::cout << "error: " << er.what() << "\n";
    }
    if (PrinterGuard::flag == 0) {
        std::cout << "free\n";
    } else {
        std::cout << "busy\n";
    }
}