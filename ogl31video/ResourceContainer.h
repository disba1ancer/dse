#ifndef OGL31VIDEO_RESOURCECONTAINER_H
#define OGL31VIDEO_RESOURCECONTAINER_H

#include <unordered_map>
#include <memory>
#include <concepts>

namespace dse::ogl31rbe {

template<class K, class T>
struct resource_container;

template<class K, class T>
struct resource_base
{
    friend struct resource_container<K, T>;
private:
    std::weak_ptr<T> ptr;
protected:
    K key;
};

template<class K, class T>
struct resource_container
{
    auto get_resource(const K& key) -> std::shared_ptr<T>
    {
        auto& res = resources[key];
        if (res.ptr.expired()) {
            res.key = key;
            std::shared_ptr<T> p(std::addressof(res), [this](T* res){ resources.erase(res->key); });
            res.ptr = std::weak_ptr<T>(p);
            return p;
        }
        return res.ptr.lock();
    }
private:
    std::unordered_map<K, T> resources;
};

} // namespace dse::dse::ogl31rbe

#endif // OGL31VIDEO_RESOURCECONTAINER_H
