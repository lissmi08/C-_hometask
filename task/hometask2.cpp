#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
#include <ostream>
#include <memory>    
#include <iomanip>
#include "Transport.hpp"
#include "Energy.hpp"
#include "Registr.hpp"
std::ostream& operator <<(std::ostream& out, InventoryItem& item) {
    item.print(out);
    return out;
}
void upd(std::vector<std::shared_ptr<InventoryItem>>& park, std::vector<InventoryItem*>& lst) {
    lst.clear();
    for (auto& x : park) {
        lst.push_back(x.get());
    }
}
bool cmp(InventoryItem* a, InventoryItem* b) {
    return *a < *b;
} 
void check(Transport& transport) {
    std::string cheker = transport.name;
    std::string new_name = "";
    for (char x : cheker) {
        if (x >= 'A' && 'Z' >= x) {
            new_name += x - 'A' + 'a';
        } else {
            new_name += x;
        }
    }
    if (new_name.find("broken") != std::string::npos) {
        throw InspectError("transport is broke");
    }
}
void count(std::vector<std::shared_ptr<InventoryItem>>& park) {
    std::cout << park.size() << "\n";
}
void count_novice(std::vector<std::shared_ptr<InventoryItem>>& park) {
    int cnt = 0;
    for (auto& x : park) {
        if (x->for_new()) {
            cnt++;
        }
    }
    std::cout << cnt << "\n";
}

void find_id(std::vector<std::shared_ptr<InventoryItem>>& park, std::string id){
    for (auto& item : park) {
        if (item->id ==  id) {
            throw DataError("Id already is");
        }
    }
}
class Helmet : public InventoryItem {
    public:
        Helmet(std::string user_id, std::string user_name) : InventoryItem(user_id, user_name) {
        }
        void print(std::ostream& out) override {
            out << id << " " << name;
        }
};

class Scooter : public Transport, public EnergyConsumer {
    public:
        Scooter(std::string user_id, std::string user_name, int user_score, double user_energy) 
            : Transport(user_id, user_name, user_score), EnergyConsumer(user_energy) {
        }
        void print(std::ostream& out) override {
            out << id << " " << name;
        }
        double dailyEnergy() override {
            return energy;
        }  
};

class ElectroBike : public Transport, public EnergyConsumer {
    public:
        ElectroBike(std::string user_id, std::string user_name, int user_score, double user_energy) : Transport(user_id, user_name, user_score), EnergyConsumer(user_energy) {
        }
        void print(std::ostream& out) override {
            out << id << " " << name;
        }
        double dailyEnergy() override {
            return energy;
        }  
};
class DocStation : public InventoryItem, public EnergyConsumer{
    public:
        DocStation(std::string user_id, std::string user_name, double user_energy): InventoryItem(user_id, user_name), EnergyConsumer(user_energy) {
        } 
        void print(std::ostream& out) override {
            out << id << " " << name;
        }
        double dailyEnergy() override {
            return energy;
        }  


};
class Bike : public Transport {
    public:
        Bike(std::string user_id, std::string user_name, int user_score) : Transport(user_id, user_name, user_score) {
        }
        void print(std::ostream& out) override {
            out << id << " " << name;
        }
};
class ElectroCar : public Transport, public EnergyConsumer {
    public:
        ElectroCar(std::string user_id, std::string user_name, int user_score, double user_energy) : Transport(user_id, user_name, user_score), EnergyConsumer(user_energy) {
        }
        void print(std::ostream& out) override {
            out << id << " " << name;
        } 
        double dailyEnergy() override {
            return energy;
        }
};
void list(std::vector<InventoryItem*> lst) {
    std::sort(lst.begin(), lst.end(), cmp);
    for (auto x : lst) {
        std::cout << *x << "\n";
    }
}
void novice(std::vector<InventoryItem*> nov) {
    std::sort(nov.begin(), nov.end(), cmp);
    Register<InventoryItem*, 100> chose;
    for (auto& x : nov) {
        if(x->for_new()) {
            chose.add(x);
        }
    }
    std::cout << chose;
}
void energy(std::vector<InventoryItem*> vec) {
    double summ = 0;
    for (auto& x : vec) {
        auto* check = dynamic_cast<EnergyConsumer*>(x);
        if (check != nullptr) {
            summ += check->dailyEnergy();
        }
    }
    std::cout << std::fixed << std::setprecision(1) << summ << "\n";
}
void remove(std::vector<std::shared_ptr<InventoryItem>>& park, std::string id) {
    auto it = park.begin();
    while (it != park.end()) {
        if (it->get()->id == id) {
            park.erase(it);
            return;
        }
        it++;
    }
    throw DataError("is not find");
}
int main() { 

    std::vector<std::shared_ptr<InventoryItem>> park;
    std::vector<InventoryItem*> lst;
    std::string command;
    std::weak_ptr<InventoryItem> focus;
    while (true) {
        std::cin >> command;
        try {
            if (command == "quit") {
                break;
            }
            if (command == "list") {
                upd(park, lst);
                list(lst);
                continue;
            }
            if (command == "novice") {
                upd(park, lst);
                novice(lst);
                continue;
            }

            if (command == "count_novice") {
                count_novice(park);
                continue;
            }
            if (command == "energy") {
                upd(park, lst);
                energy(lst);
                continue;
            }
            if (command == "count") {
                count(park);
                continue;
            }
            if (command == "add") {
                std::cin >> command;
                if (command == "helmet") {
                    std::string id;
                    std::string name;
                    std::cin >> id >> name;
                    find_id(park, id);
                    park.push_back(std::make_shared<Helmet>(id, name));
                    continue;
                }
                if (command == "bike") {
                    std::string id;
                    std::string name;
                    int score;
                    std::cin >> id >> name >> score;
                    find_id(park, id);
                    auto candidate = std::make_unique<Bike>(id, name, score);
                    check(*candidate);
                    park.push_back(std::move(candidate));
                    continue;
                }
                if (command == "scooter") {
                    std::string id;
                    std::string name;
                    int score;
                    double energy;
                    std::cin >> id >> name >> energy >> score;
                    find_id(park, id);
                    auto candidate = std::make_unique<Scooter>(id, name, score, energy);
                    check(*candidate);
                    park.push_back(std::move(candidate));
                    continue;
                }
                if (command == "ebike") {
                    std::string id;
                    std::string name;
                    int score;
                    double energy;
                    std::cin >> id >> name >> energy >> score;
                    find_id(park, id);
                    auto candidate = std::make_unique<ElectroBike>(id, name, score, energy);
                    check(*candidate);
                    park.push_back(std::move(candidate));
                    continue;
                }
                if (command == "dock") {
                    std::string id;
                    std::string name;
                    double energy;
                    std::cin >> id >> name >> energy;
                    find_id(park, id);
                    park.push_back(std::make_shared<DocStation>(id, name, energy));
                    continue;
                }
                
                if (command == "car") {
                    std::string id;
                    std::string name;
                    int score;
                    double energy;
                    std::cin >> id >> name >> energy >> score;
                    find_id(park, id);
                    auto candidate = std::make_unique<ElectroCar>(id, name, score, energy);
                    check(*candidate);
                    park.push_back(std::move(candidate));
                    continue;
                }
            }
            if (command == "remove") {
                std::string id;
                std::cin >> id;
                remove(park, id);
                continue;
            }
            if (command == "focus") {
                std::string id;
                std::cin >> id;
                int flag  = 1;
                for (auto it = park.begin(); it != park.end(); it++) {
                    auto ptr = *it;
                    if (ptr->id == id) {
                        focus = ptr;
                        flag = 0;
                        break;
                    }
                }
                if (flag) {
                    throw DataError ("is not find");
                }
            }

            if (command == "show_focus") {
                auto need = focus.lock();
                if (need) {
                    std::cout << *need << "\n";
                } else {
                    std::cout << "expired" << "\n";
                }
            }
        }
            catch (FleetError& error) {
                std::cout << "error " <<  error.what() << "\n";
            }
    }
}