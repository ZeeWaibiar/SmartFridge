#ifndef GROCERY_BASKET_H
#define GROCERY_BASKET_H
#include <algorithm>
#include <vector>
#include <map>
#include "utils.h"

class Fridge;
class Recipe;

class GroceryBasket {
public:
    using bucket_id_type = uint64_t;
    using bucket_type = uint64_t;
    using id_type = uint64_t;
    using storage_type = std::map<bucket_id_type, bucket_type>;

    GroceryBasket() = default;

    template<range_of_t<id_type> Container>
    GroceryBasket(Container&& ingredients) {
        Build(std::forward<Container>(ingredients));
    }

    GroceryBasket(const storage_type& buckets);

    GroceryBasket(const std::initializer_list<id_type> ingredients) {
        Build(ingredients);
    };

    ~GroceryBasket() = default;

    [[nodiscard]]const storage_type& GetBuckets() const;
protected:
    struct Storage {
        storage_type buckets;

        static constexpr uint8_t BUCKET_WIDTH = sizeof(bucket_type) * 8;
    };

    Storage storage_;

    template <range_of_t<id_type> Container>
    void Build(Container&& ingredients) {
        for (const id_type value : ingredients) {
            const bucket_id_type bucket_id = value / Storage::BUCKET_WIDTH;
            const bucket_type bit = value % Storage::BUCKET_WIDTH;
            storage_.buckets[bucket_id] |= (1ULL << bit);
        }
    }
};

GroceryBasket Compare(const Fridge&, const Recipe&);

#endif //GROCERY_BASKET_H