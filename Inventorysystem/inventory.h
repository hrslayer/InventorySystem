#pragma once
#include <algorithm> 
#include <utility>   
#include <iostream>

using namespace std;

template <typename T>
class Inventory {
private:
    T* pItems_;
    int capacity_;
    int size_;

public:
    // 생성자
    explicit Inventory(int capacity = 10)
        : pItems_(nullptr), capacity_(capacity), size_(0)
    {
        if (capacity_ <= 0) capacity_ = 1;
        pItems_ = new T[capacity_];
    }

    // 소멸자
    ~Inventory() {
        delete[] pItems_;
        pItems_ = nullptr;
        capacity_ = 0;
        size_ = 0;
    }

    // 복사 생성자 (깊은 복사)
    Inventory(const Inventory& other)
        : pItems_(nullptr), capacity_(other.capacity_), size_(other.size_)
    {
        pItems_ = new T[capacity_];
        for (int i = 0; i < size_; ++i) pItems_[i] = other.pItems_[i];
        cout << "인벤토리 복사 완료" << endl;
    }

    // 복사 대입 연산자 
    Inventory& operator=(Inventory other) {
        swap(pItems_, other.pItems_);
        swap(capacity_, other.capacity_);
        swap(size_, other.size_);
        return *this;
    }

    // 이동 생성자
    Inventory(Inventory&& other) noexcept
        : pItems_(other.pItems_), capacity_(other.capacity_), size_(other.size_) {
        other.pItems_ = nullptr;
        other.capacity_ = 0;
        other.size_ = 0;
    }

    // 이동 대입 연산자
    Inventory& operator=(Inventory&& other) noexcept {
        if (this != &other) {
            delete[] pItems_;
            pItems_ = other.pItems_;
            capacity_ = other.capacity_;
            size_ = other.size_;
            other.pItems_ = nullptr;
            other.capacity_ = 0;
            other.size_ = 0;
        }
        return *this;
    }

    // 깊은 복사
    void Assign(const Inventory& other) {
        if (this == &other) return;

        if (capacity_ < other.size_) {
            T* newBuf = new T[other.capacity_];
            delete[] pItems_;
            pItems_ = newBuf;
            capacity_ = other.capacity_;
        }

        size_ = other.size_;
        for (int i = 0; i < size_; ++i) pItems_[i] = other.pItems_[i];
    }

    // 크기/용량 조회
    int GetSize() const { return size_; }
    int GetCapacity() const { return capacity_; }

    // 용량 변경 (축소 시 잘림)
    void Resize(int newCapacity) {
        if (newCapacity <= 0) newCapacity = 1;
        if (newCapacity == capacity_) return;

        T* newBuf = new T[newCapacity];
        int newSize = (size_ < newCapacity) ? size_ : newCapacity;
        for (int i = 0; i < newSize; ++i) newBuf[i] = pItems_[i];

        delete[] pItems_;
        pItems_ = newBuf;
        capacity_ = newCapacity;
        size_ = newSize;
    }

    // 아이템 추가: 꽉 차면 2배로 자동 확장
    void AddItem(const T& item) {
        if (size_ >= capacity_) {
            int newCap = (capacity_ > 0) ? capacity_ * 2 : 1;
            Resize(newCap);
        }
        pItems_[size_] = item;
        ++size_;
    }

    // 마지막 아이템 제거
    void RemoveLastItem() {
        if (size_ > 0) --size_;
        else cout << "인벤토리가 비어있습니다." << endl;
    }

    // 모든 아이템 출력
    void PrintAllItems() const {
        if (size_ == 0) {
            cout << "(비어있음)" << endl;
            return;
        }
        for (int i = 0; i < size_; ++i) pItems_[i].PrintInfo();
    }

    // 가격 오름차순 정렬
    void SortItems(bool (*compare)(const T&, const T&)) {
        sort(pItems_, pItems_ + size_, compare);
    }
};

