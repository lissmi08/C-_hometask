#include "Inventory.hpp"
class Transport: public InventoryItem {
    public:
        int score;
        Transport(std::string user_id, std::string user_name, int score);
        bool for_new() override;
};