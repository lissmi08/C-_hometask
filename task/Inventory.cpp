
#include "Inventory.hpp"
InventoryItem::InventoryItem (std::string user_id, std::string user_name) : id(user_id), name(user_name) {
}
bool InventoryItem::operator<(const InventoryItem& x) const {
            return id < x.id;
}
bool InventoryItem::for_new() {
    return false;
}
bool InventoryItem::operator==(InventoryItem& next) {
    return id == next.id;
}

