#pragma once

#include <optional>
#include <unordered_map>
#include <utility>
#include <vector>

// Generic hash table keyed by a Key extracted from T via KeyExtractor.
// Thin wrapper over std::unordered_map (which already does the real
// collision-resolution/rehashing work) so the vector / hash / tree
// comparison in the benchmark harness has three matching custom container
// types, and hash lookup generalizes beyond Course the same way BST<T> does.
template <typename T, typename Key, typename KeyExtractor, typename Hash = std::hash<Key>>
class HashTable
{
public:
    void insert(T value)
    {
        Key key = keyExtractor(value);
        table[key] = std::move(value);
    }

    // Returns the matching value, or std::nullopt if not found.
    std::optional<T> find(const Key &key) const
    {
        auto it = table.find(key);
        if (it == table.end())
        {
            return std::nullopt;
        }
        return it->second;
    }

    std::vector<T> getAll() const
    {
        std::vector<T> out;
        out.reserve(table.size());
        for (const auto &entry : table)
        {
            out.push_back(entry.second);
        }
        return out;
    }

    std::size_t size() const { return table.size(); }

private:
    std::unordered_map<Key, T, Hash> table;
    KeyExtractor keyExtractor{};
};
