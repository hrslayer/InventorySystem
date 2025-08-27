#include <iostream>
#include <string>
#include <utility> // std::swap
using namespace std;

template <typename T>
class Inventory {
private:
    T* pItems_;    // 동적 배열 포인터
    int  capacity_;  // 저장 가능 최대 개수
    int  size_;      // 현재 보유 개수

public:
    // 생성자
    explicit Inventory(int capacity = 10)
        : pItems_(nullptr), capacity_(capacity), size_(0)
    {
        if (capacity_ <= 0) capacity_ = 1;         // 최소 1 보정
        pItems_ = new T[capacity_];                // 힙 메모리 할당
    }

    // 소멸자
    ~Inventory() {
        delete[] pItems_;
        pItems_ = nullptr;
        capacity_ = 0;
        size_ = 0;
    }

    // 복사 생성자 (deep copy)
    Inventory(const Inventory& other)
        : pItems_(nullptr), capacity_(other.capacity_), size_(other.size_) {
        pItems_ = new T[capacity_];
        for (int i = 0; i < size_; ++i) pItems_[i] = other.pItems_[i];
    }

    // 복사 대입 연산자 (copy-and-swap)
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

    // 아이템 추가
    void AddItem(const T& item) {
        if (size_ < capacity_) {
            pItems_[size_] = item;
            ++size_;
        }
        else {
            cout << "인벤토리가 꽉 찼습니다!" << endl;
        }
    }

    // 마지막 아이템 제거(논리적 제거)
    void RemoveLastItem() {
        if (size_ > 0) {
            --size_;
        }
        else {
            cout << "인벤토리가 비어있습니다." << endl;
        }
    }

    // 현재 크기 반환
    int GetSize() const { return size_; }

    // 최대 용량 반환
    int GetCapacity() const { return capacity_; }

    // 모든 아이템 정보 출력 (T는 PrintInfo() const 필요)
    void PrintAllItems() const {
        if (size_ == 0) {
            cout << "(비어있음)" << endl;
            return;
        }
        for (int i = 0; i < size_; ++i) {
            pItems_[i].PrintInfo();
        }
    }
};

// ===== 아래는 사용 예시(테스트용) =====
struct Item {
    string name_;
    int    price_;
    void PrintInfo() const {
        cout << "[이름: " << name_ << ", 가격: " << price_ << "G]" << endl;
    }
};

struct Weapon {
    string name_;
    int    atk_;
    void PrintInfo() const {
        cout << "[무기: " << name_ << ", 공격력: " << atk_ << "]" << endl;
    }
};

struct Potion {
    string name_;
    int    heal_;
    void PrintInfo() const {
        cout << "[포션: " << name_ << ", 회복량: " << heal_ << "]" << endl;
    }
};

int main() {
    // Item 인벤토리
    Inventory<Item> invItem(3);
    invItem.AddItem({ "빵", 5 });
    invItem.AddItem({ "물약 재료", 2 });
    invItem.AddItem({ "보석", 100 });
    invItem.AddItem({ "초과", 1 }); // 용량 초과
    cout << "Item 인벤토리 (" << invItem.GetSize() << "/" << invItem.GetCapacity() << ")\n";
    invItem.PrintAllItems();
    invItem.RemoveLastItem();
    invItem.RemoveLastItem();
    invItem.RemoveLastItem();
    invItem.RemoveLastItem(); // 비어있음
    invItem.PrintAllItems();

    // Weapon 인벤토리
    Inventory<Weapon> invWeapon; // 기본 용량 10
    invWeapon.AddItem({ "청동검", 7 });
    invWeapon.AddItem({ "강철검", 12 });
    cout << "\nWeapon 인벤토리 (" << invWeapon.GetSize() << "/" << invWeapon.GetCapacity() << ")\n";
    invWeapon.PrintAllItems();

    // Potion 인벤토리
    Inventory<Potion> invPotion(2);
    invPotion.AddItem({ "소형 회복약", 50 });
    invPotion.AddItem({ "중형 회복약", 120 });
    cout << "\nPotion 인벤토리 (" << invPotion.GetSize() << "/" << invPotion.GetCapacity() << ")\n";
    invPotion.PrintAllItems();

    return 0;
}
