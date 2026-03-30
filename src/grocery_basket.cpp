#include "../include/SmartFridge/grocery_basket.h"
#include "../include/SmartFridge/fridge.h"
#include "../include/SmartFridge/recipe.h"

GroceryBasket::GroceryBasket(const storage_type &buckets): storage_(buckets) {}

const GroceryBasket::storage_type& GroceryBasket::GetBuckets() const{
    return storage_.buckets;
}

GroceryBasket Compare(const Fridge& first, const Recipe& second) {
    auto& f_bucket = first.GetBuckets();
    auto& r_bucket = second.GetBuckets();
    auto f_it = f_bucket.begin();
    auto r_it = r_bucket.begin();
    GroceryBasket::storage_type buckets;
    while (f_it != f_bucket.end() && r_it != r_bucket.end()) {
        if (f_it->first > r_it->first) {
            buckets.insert(*r_it);
            ++r_it;
        }
        else if (f_it->first < r_it->first) {
            ++f_it;
        }
        else if (f_it->first == r_it->first) {
            auto current = ~(f_it->second) & r_it->second;
            if (current) {
                buckets.insert(std::make_pair(r_it->first, current));
            }
            ++r_it;
            ++f_it;
        }
    }
    return buckets;
}