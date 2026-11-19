#include <string>
#include <ostream>
class InventoryItem {
    public:
        std::string id;       
        std::string name;
        InventoryItem (std::string user_id, std::string user_name);
        virtual void print(std::ostream& out) = 0;
        bool operator<(const InventoryItem& x) const;
        bool operator==(InventoryItem& next);
        virtual bool for_new();
        virtual ~InventoryItem() = default;
};