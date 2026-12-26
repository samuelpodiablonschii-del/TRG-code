#ifndef TRG_MEMORY_OBJECTS_H
#define TRG_MEMORY_OBJECTS_H

// Ergonomic, type-safe C++ containers for TRG's memory library.
// C++17; include after TRG-Memory.h. These are owning values, not raw pointers.
#include "TRG-Memory.h"
#include <any>
#include <optional>
#include <unordered_map>
#include <memory>
#include <variant>
#include <functional>

namespace trg::memory {

template<class T> class Vector {
    std::vector<T> values_;
public:
    using value_type = T;
    std::size_t size() const noexcept { return values_.size(); }
    bool empty() const noexcept { return values_.empty(); }
    void reserve(std::size_t n) { values_.reserve(n); }
    void push(T value) { values_.push_back(std::move(value)); }
    template<class... A> T& emplace(A&&... args) { return values_.emplace_back(std::forward<A>(args)...); }
    bool insert(std::size_t at, T value) { if (at > size()) return false; values_.insert(values_.begin()+static_cast<std::ptrdiff_t>(at),std::move(value)); return true; }
    bool erase(std::size_t at) { if (at >= size()) return false; values_.erase(values_.begin()+static_cast<std::ptrdiff_t>(at)); return true; }
    T* get(std::size_t at) noexcept { return at < size() ? &values_[at] : nullptr; }
    const T* get(std::size_t at) const noexcept { return at < size() ? &values_[at] : nullptr; }
    T& at(std::size_t at) { return values_.at(at); }
    const T& at(std::size_t at) const { return values_.at(at); }
    void clear() noexcept { values_.clear(); }
    void sort() { std::sort(values_.begin(),values_.end()); }
    auto begin() noexcept { return values_.begin(); }
    auto end() noexcept { return values_.end(); }
    auto begin() const noexcept { return values_.begin(); }
    auto end() const noexcept { return values_.end(); }
};

template<class K,class V,class Hash=std::hash<K>> class Map {
    std::unordered_map<K,V,Hash> values_;
public:
    std::size_t size() const noexcept { return values_.size(); }
    bool empty() const noexcept { return values_.empty(); }
    bool contains(const K& key) const { return values_.find(key)!=values_.end(); }
    void set(K key,V value) { values_.insert_or_assign(std::move(key),std::move(value)); }
    V* get(const K& key) noexcept { auto i=values_.find(key); return i==values_.end()?nullptr:&i->second; }
    const V* get(const K& key) const noexcept { auto i=values_.find(key); return i==values_.end()?nullptr:&i->second; }
    bool erase(const K& key) { return values_.erase(key)!=0; }
    void clear() noexcept { values_.clear(); }
    auto begin() noexcept { return values_.begin(); }
    auto end() noexcept { return values_.end(); }
    auto begin() const noexcept { return values_.begin(); }
    auto end() const noexcept { return values_.end(); }
};

// Heterogeneous records: fields retain their C++ type and get<T> checks it.
class Object {
    std::unordered_map<std::string,std::any> fields_;
public:
    template<class T> void set(std::string name,T value) { fields_.insert_or_assign(std::move(name),std::any(std::move(value))); }
    template<class T> T* get(const std::string& name) noexcept {
        auto i=fields_.find(name); return i==fields_.end()?nullptr:std::any_cast<T>(&i->second);
    }
    template<class T> const T* get(const std::string& name) const noexcept {
        auto i=fields_.find(name); return i==fields_.end()?nullptr:std::any_cast<T>(&i->second);
    }
    bool has(const std::string& name) const { return fields_.find(name)!=fields_.end(); }
    bool erase(const std::string& name) { return fields_.erase(name)!=0; }
    std::size_t size() const noexcept { return fields_.size(); }
};

template<class T> using Optional = std::optional<T>;
template<class T> using Box = std::unique_ptr<T>;
template<class T> using Shared = std::shared_ptr<T>;

template<class T> class Result {
    struct Error { std::string message; };
    std::variant<T,Error> data_;
    explicit Result(T value):data_(std::in_place_index<0>,std::move(value)){}
    explicit Result(Error error):data_(std::in_place_index<1>,std::move(error)){}
public:
    static Result success(T value) { return Result(std::move(value)); }
    static Result failure(std::string error) { return Result(Error{std::move(error)}); }
    bool ok() const noexcept { return data_.index()==0; }
    T* value() noexcept { return std::get_if<0>(&data_); }
    const T* value() const noexcept { return std::get_if<0>(&data_); }
    const std::string* error() const noexcept {
        const auto* e=std::get_if<1>(&data_); return e?&e->message:nullptr;
    }
};

class Allocation {
    std::string handle_;
public:
    Allocation() = default;
    explicit Allocation(std::size_t bytes) {
        std::string error;
        if (!allocate(bytes,handle_,error)) throw std::runtime_error(error);
    }
    Allocation(const Allocation&)=delete;
    Allocation& operator=(const Allocation&)=delete;
    Allocation(Allocation&& other) noexcept : handle_(std::move(other.handle_)) { other.handle_.clear(); }
    Allocation& operator=(Allocation&& other) noexcept {
        if(this!=&other){ releaseNow(); handle_=std::move(other.handle_); other.handle_.clear(); } return *this;
    }
    ~Allocation(){ releaseNow(); }
    bool valid() const noexcept { return !handle_.empty(); }
    const std::string& handle() const noexcept { return handle_; }
    bool resize(std::size_t bytes,std::string& error) {
        if(!valid()){error="allocation is empty";return false;}
        std::string next; if(!trg::memory::resize(handle_,bytes,next,error))return false;
        handle_=std::move(next); return true;
    }
    bool read(const std::string& type,std::string& value,std::string& error) const {
        if(!valid()){error="allocation is empty";return false;}
        return trg::memory::read(handle_,type,value,error);
    }
    bool write(const std::string& type,const std::string& value,std::string& error) {
        if(!valid()){error="allocation is empty";return false;}
        return trg::memory::write(handle_,type,value,error);
    }
    bool releaseNow() noexcept {
        if(handle_.empty())return true;
        std::string error; const bool ok=trg::memory::release(handle_,error);
        if(ok)handle_.clear(); return ok;
    }
};

} // namespace trg::memory
#endif
