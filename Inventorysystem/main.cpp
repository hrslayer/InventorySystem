#include "Item.h"
#include "Inventory.h"
#include <iostream>
#include <limits>   
using namespace std;

void PrintMenu() {
    cout << "\n===== 인벤토리 메뉴 =====\n";
    cout << "1. 아이템 추가\n";
    cout << "2. 마지막 아이템 제거\n";
    cout << "3. 모든 아이템 출력\n";
    cout << "4. 가격 오름차순 정렬\n";
    cout << "5. 용량 변경(Resize)\n";
    cout << "6. 현재 크기/용량 보기\n";
    cout << "7. 복사본 만들고 출력 (복사 생성자)\n";
    cout << "8. Assign 깊은복사 실행\n";
    cout << "9. 종료\n";
    cout << "번호를 선택하세요: ";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    Inventory<Item> inv(3);

    // 초기 아이템 1개 지급 & 상태 출력
    inv.AddItem({ "나이프", 10 });
    cout << "초기 아이템이 지급되었습니다.\n";
    cout << "현재 인벤토리 (" << inv.GetSize() << "/" << inv.GetCapacity() << ")\n";
    inv.PrintAllItems();

    Inventory<Item> another(2); 

    while (true) {
        PrintMenu();
        int sel;
        if (!(cin >> sel)) {
            cout << "숫자를 입력하세요.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (sel == 1) {
            // 아이템 추가
            string name;
            cout << "아이템 이름: ";
            cin >> name;
            int price;
            cout << "아이템 가격(G): ";
            cin >> price;
            inv.AddItem({ name, price });
            cout << "추가 완료. 현재 (" << inv.GetSize() << "/" << inv.GetCapacity() << ")\n";

        }
        else if (sel == 2) {
            // 마지막 아이템 제거
            inv.RemoveLastItem();

        }
        else if (sel == 3) {
            // 모든 아이템 출력
            cout << "=== 인벤토리 목록 ===\n";
            inv.PrintAllItems();

        }
        else if (sel == 4) {
            // 가격 정렬
            inv.SortItems(compareItemsByPrice);
            cout << "가격 오름차순으로 정렬했습니다.\n";

        }
        else if (sel == 5) {
            // 용량 변경
            int newCap; 
            cout << "새 용량을 입력하세요: ";
            cin >> newCap;
            inv.Resize(newCap);
            cout << "용량 변경 완료. 현재 (" << inv.GetSize() << "/" << inv.GetCapacity() << ")\n";

        }
        else if (sel == 6) {
            // 크기/용량 보기
            cout << "크기: " << inv.GetSize() << ", 용량: " << inv.GetCapacity() << "\n";

        }
        else if (sel == 7) {
            // 복사본 생성 후 출력 (복사 생성자)
            {
                Inventory<Item> copied(inv);
                cout << "=== 복사본 인벤토리 ===\n";
                copied.PrintAllItems();
            }

        }
        else if (sel == 8) {
            // Assign 테스트: another <- inv
            another.Assign(inv);
            cout << "another 인벤토리에 Assign 완료. ("
                << another.GetSize() << "/" << another.GetCapacity() << ")\n";
            cout << "=== another 목록 ===\n";
            another.PrintAllItems();

        }
        else if (sel == 9) {
            cout << "프로그램을 종료합니다.\n";
            break;

        }
        else {
            cout << "1~9 중에서 선택하세요.\n";
        }
    }

    return 0;
}
