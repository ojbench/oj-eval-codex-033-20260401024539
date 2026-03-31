#ifndef SJTU_LIST_HPP
#define SJTU_LIST_HPP

#include <cstddef>
#include <utility>

namespace sjtu {

template <typename T>
class list {
protected:
  struct base_node {
    base_node *prev;
    base_node *next;
    base_node() : prev(this), next(this) {}
  };

  struct node : base_node {
    T value;
    template <typename U>
    explicit node(U &&v) : base_node(), value(std::forward<U>(v)) {}
  };

protected:
  base_node head; // sentinel
  size_t sz = 0;

  base_node *insert_node(base_node *pos, base_node *cur) {
    // insert cur before pos
    cur->prev = pos->prev;
    cur->next = pos;
    pos->prev->next = cur;
    pos->prev = cur;
    ++sz;
    return cur;
  }

  base_node *erase_node(base_node *pos) {
    // remove pos from list (pos is not head)
    base_node *nxt = pos->next;
    pos->prev->next = pos->next;
    pos->next->prev = pos->prev;
    --sz;
    return nxt;
  }

public:
  class const_iterator;

  class iterator {
    friend class list;
    friend class const_iterator;
  private:
    base_node *ptr = nullptr;
  public:
    iterator() = default;
    explicit iterator(base_node *p) : ptr(p) {}

    iterator operator++(int) { iterator tmp = *this; ++(*this); return tmp; }
    iterator &operator++() { if (ptr) ptr = ptr->next; return *this; }
    iterator operator--(int) { iterator tmp = *this; --(*this); return tmp; }
    iterator &operator--() { if (ptr) ptr = ptr->prev; return *this; }

    T &operator*() const { return static_cast<node*>(ptr)->value; }
    T *operator->() const noexcept { return &static_cast<node*>(ptr)->value; }

    bool operator==(const iterator &rhs) const { return ptr == rhs.ptr; }
    bool operator==(const const_iterator &rhs) const { return ptr == rhs.ptr; }
    bool operator!=(const iterator &rhs) const { return ptr != rhs.ptr; }
    bool operator!=(const const_iterator &rhs) const { return ptr != rhs.ptr; }
  };

  class const_iterator {
    friend class list;
  private:
    const base_node *ptr = nullptr;
  public:
    const_iterator() = default;
    explicit const_iterator(const base_node *p) : ptr(p) {}
    const_iterator(const iterator &it) : ptr(it.ptr) {}

    const_iterator operator++(int) { const_iterator tmp = *this; ++(*this); return tmp; }
    const_iterator &operator++() { if (ptr) ptr = ptr->next; return *this; }
    const_iterator operator--(int) { const_iterator tmp = *this; --(*this); return tmp; }
    const_iterator &operator--() { if (ptr) ptr = ptr->prev; return *this; }

    const T &operator*() const { return static_cast<const node*>(ptr)->value; }
    const T *operator->() const noexcept { return &static_cast<const node*>(ptr)->value; }

    bool operator==(const const_iterator &rhs) const { return ptr == rhs.ptr; }
    bool operator==(const iterator &rhs) const { return ptr == rhs.ptr; }
    bool operator!=(const const_iterator &rhs) const { return ptr != rhs.ptr; }
    bool operator!=(const iterator &rhs) const { return ptr != rhs.ptr; }
  };

  

  list() = default;

  list(const list &other) : list() {
    for (auto it = other.cbegin(); it != other.cend(); ++it) {
      push_back(*it);
    }
  }

  list &operator=(const list &other) {
    if (this == &other) return *this;
    clear();
    for (auto it = other.cbegin(); it != other.cend(); ++it) {
      push_back(*it);
    }
    return *this;
  }

  ~list() { clear(); }

  T &front() { return static_cast<node*>(head.next)->value; }
  T &back()  { return static_cast<node*>(head.prev)->value; }
  const T &front() const { return static_cast<const node*>(head.next)->value; }
  const T &back()  const { return static_cast<const node*>(head.prev)->value; }

  iterator begin() { return iterator(head.next); }
  const_iterator cbegin() const { return const_iterator(head.next); }

  iterator end() { return iterator(const_cast<base_node*>(&head)); }
  const_iterator cend() const { return const_iterator(&head); }

  bool empty() const { return sz == 0; }
  size_t size() const { return sz; }

  void clear() {
    base_node *cur = head.next;
    while (cur != &head) {
      base_node *nxt = cur->next;
      delete static_cast<node*>(cur);
      cur = nxt;
    }
    head.next = head.prev = &head;
    sz = 0;
  }

  iterator insert(iterator pos, const T &value) {
    base_node *p = pos.ptr;
    node *nd = new node(value);
    insert_node(p, nd);
    return iterator(nd);
  }

  iterator erase(iterator pos) {
    base_node *p = pos.ptr;
    base_node *nxt = erase_node(p);
    delete static_cast<node*>(p);
    return iterator(nxt);
  }

  void push_front(const T &value) { insert(begin(), value); }
  void push_back (const T &value) { insert(end(), value); }

  void pop_front() { erase(begin()); }
  void pop_back () { iterator it(head.prev); erase(it); }
};

} // namespace sjtu

#endif // SJTU_LIST_HPP
