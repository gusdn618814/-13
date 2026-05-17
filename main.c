#include "LinkedList.h"

void printMenu() {
    printf("\n========== 정수 연결 리스트 메뉴 ==========\n");
    printf("  1. 맨 앞에 추가\n");
    printf("  2. 맨 뒤에 추가\n");
    printf("  3. 특정 위치에 추가\n");
    printf("  4. 특정 위치 삭제\n");
    printf("  5. 전체 목록 출력\n");
    printf("  6. 리스트 크기 확인\n");
    printf("  0. 종료\n");
    printf("==========================================\n");
    printf("선택: ");
}

/* at번째(0-based) 노드 포인터 반환, 없으면 NULL */
PointType* getNodeAt(LinkedList* li, int at) {
    if (at < 0 || at >= li->size) return NULL;
    PointType* cur = li->head;
    for (int i = 0; i < at; i++) cur = cur->next;
    return cur;
}

int main() {
    LinkedList* li = createLinkedList();
    if (li == NULL) {
        printf("리스트 생성 실패\n");
        return 1;
    }

    int choice;
    while (1) {
        printMenu();
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("  [오류] 숫자를 입력하세요.\n");
            continue;
        }

        if (choice == 0) {
            /* 종료: 모든 메모리 해제 */
            destroyLinkedList(li);
            printf("\n  모든 메모리를 해제하고 프로그램을 종료합니다.\n");
            break;

        } else if (choice == 1) {
            /* 맨 앞에 추가 */
            int val;
            printf("  추가할 정수 입력: ");
            scanf("%d", &val);
            insertFirstLinkedList(li, (PointType){val, 0, NULL});
            printf("  [%d] 을(를) 맨 앞에 추가했습니다.\n", val);

        } else if (choice == 2) {
            /* 맨 뒤에 추가 */
            /* insertLastLinkedList는 head가 NULL이면 crash하므로 비어있으면 insertFirst 사용 */
            int val;
            printf("  추가할 정수 입력: ");
            scanf("%d", &val);
            if (isEmptyLinkedList(li)) {
                insertFirstLinkedList(li, (PointType){val, 0, NULL});
            } else {
                insertLastLinkedList(li, (PointType){val, 0, NULL});
            }
            printf("  [%d] 을(를) 맨 뒤에 추가했습니다.\n", val);

        } else if (choice == 3) {
            /* 특정 위치에 추가 */
            int pos, val;
            printf("  삽입할 위치(index, 0부터 시작) 입력: ");
            scanf("%d", &pos);
            if (pos < 0 || pos > li->size) {
                printf("  [오류] 유효하지 않은 위치입니다. (0 ~ %d)\n", li->size);
                continue;
            }
            printf("  추가할 정수 입력: ");
            scanf("%d", &val);
            /* pos==0이면 pre=NULL → insertItemLinkedList가 맨 앞 삽입 처리 */
            PointType* pre = (pos == 0) ? NULL : getNodeAt(li, pos - 1);
            insertItemLinkedList(li, pre, (PointType){val, 0, NULL});
            printf("  [%d] 을(를) %d번 위치에 추가했습니다.\n", val, pos);

        } else if (choice == 4) {
            /* 특정 위치 삭제 */
            if (isEmptyLinkedList(li)) {
                printf("  [오류] 리스트가 비어 있습니다.\n");
                continue;
            }
            int pos;
            printf("  삭제할 위치(index, 0부터 시작) 입력: ");
            scanf("%d", &pos);
            if (pos < 0 || pos >= li->size) {
                printf("  [오류] 유효하지 않은 위치입니다. (0 ~ %d)\n", li->size - 1);
                continue;
            }
            /* 삭제 전에 값 먼저 저장 (deleteAtLinkedList는 값을 반환하지 않음) */
            PointType* target = getNodeAt(li, pos);
            int deletedVal = target->x;
            deleteAtLinkedList(li, pos);
            printf("  %d번 위치의 값 [%d] 을(를) 삭제했습니다.\n", pos, deletedVal);

        } else if (choice == 5) {
            /* 전체 목록 출력 */
            if (isEmptyLinkedList(li)) {
                printf("  (리스트가 비어 있습니다)\n");
            } else {
                printf("  === 현재 리스트 (크기: %d) ===\n", li->size);
                PointType* cur = li->head;
                int i = 0;
                while (cur != NULL) {
                    printf("  [%d] %d\n", i++, cur->x);
                    cur = cur->next;
                }
                printf("  ==============================\n");
            }

        } else if (choice == 6) {
            /* 리스트 크기 확인 */
            printf("  현재 리스트 크기: %d\n", sizeLinkedList(li));

        } else {
            printf("  [오류] 올바른 메뉴 번호를 선택하세요.\n");
        }
    }

    return 0;
}
