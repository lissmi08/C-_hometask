#include "Transport.hpp"
#include "Errors.hpp"
#include <cctype>
Transport::Transport(std::string user_id, std::string user_name, int user_score) : InventoryItem(user_id, user_name), score(user_score) {
    if (score < 1 || 10 < score) {
        throw DataError("wrong score");
    }
}
bool Transport::for_new() {
    return score >= 6;
}