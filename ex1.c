#include <stdio.h>
#include <stdlib.h>

/* Cấu trúc của một mắt xích (node) */
struct node {
    int data;
    struct node* next;
};

/* Hàm phụ trợ từ Lecture 06: Cấp phát bộ nhớ cho một node mới */
struct node* nalloc(int data) {
    struct node* p = (struct node*)malloc(sizeof(struct node));
    if (p != NULL) {
        p->data = data;
        p->next = NULL;
    }
    return p;
}

/* (a) Hiển thị toàn bộ danh sách */
void display(struct node* head) {
    struct node* p;
    printf("Danh sach hien tai: ");
    for (p = head; p != NULL; p = p->next) {
        printf("%d -> ", p->data);
    }
    printf("NULL\n");
}

/* (b) Thêm một phần tử vào CUỐI danh sách */
struct node* addback(struct node* head, int data) {
    struct node* new_node = nalloc(data);
    if (new_node == NULL) return head; /* Hết bộ nhớ RAM */

    /* Nếu danh sách đang trống, người mới chính là người đứng đầu (head) */
    if (head == NULL) {
        return new_node;
    }

    /* Nếu đã có người, chạy dọc theo hàng để tìm người đứng cuối cùng */
    struct node* curr = head;
    while (curr->next != NULL) {
        curr = curr->next;
    }
    
    /* Bảo người cuối cùng nắm lấy tay của người mới */
    curr->next = new_node;
    return head;
}

/* (c) Tìm kiếm phần tử theo giá trị */
struct node* find(struct node* head, int data) {
    struct node* p;
    for (p = head; p != NULL; p = p->next) {
        if (p->data == data) {
            return p; /* Tìm thấy, trả về địa chỉ của người này */
        }
    }
    return NULL; /* Không tìm thấy */
}

/* (d) Xóa một phần tử đã biết địa chỉ (pelement) khỏi danh sách */
struct node* delnode(struct node* head, struct node* pelement) {
    /* Kiểm tra an toàn: Nếu danh sách rỗng hoặc con trỏ rỗng thì không làm gì cả */
    if (head == NULL || pelement == NULL) return head;

    /* Trường hợp đặc biệt: Người cần xóa chính là người đứng đầu (head) */
    if (head == pelement) {
        struct node* new_head = head->next; /* Chuyển chức đội trưởng cho người thứ 2 */
        free(head);                         /* Giải phóng phòng của đội trưởng cũ */
        return new_head;
    }

    /* Trường hợp chung: Tìm người đứng NGAY TRƯỚC người cần xóa */
    struct node* curr = head;
    while (curr->next != NULL && curr->next != pelement) {
        curr = curr->next;
    }

    /* Nếu tìm đúng người đứng trước, tiến hành cắt mắt xích */
    if (curr->next == pelement) {
        curr->next = pelement->next; /* Nối vòng qua người bị xóa */
        free(pelement);              /* Giải phóng bộ nhớ */
    }
    
    return head;
}

/* (e) Giải phóng toàn bộ danh sách để tránh rò rỉ bộ nhớ (Memory Leak) */
void freelist(struct node* head) {
    struct node* curr = head;
    struct node* next_node;

    while (curr != NULL) {
        next_node = curr->next; /* BƯỚC SỐNG CÒN: Cất giữ địa chỉ phòng tiếp theo trước khi trả phòng hiện tại */
        free(curr);             /* Trả phòng */
        curr = next_node;       /* Đi sang phòng tiếp theo */
    }
    printf("Da giai phong toan bo danh sach!\n");
}

/* (f) Hàm chạy thử nghiệm (Test code) */
int main() {
    struct node* head = NULL; /* Khởi tạo danh sách trống */

    /* Test hàm (b) addback: Thêm 10, 20, 30 */
    head = addback(head, 10);
    head = addback(head, 20);
    head = addback(head, 30);
    head = addback(head, 40);
    
    /* Test hàm (a) display */
    display(head);

    /* Test hàm (c) find: Tìm số 20 */
    printf("\nDang tim phan tu 20...\n");
    struct node* target = find(head, 20);
    if (target != NULL) {
        printf("Tim thay phan tu co gia tri: %d\n", target->data);
    } else {
        printf("Khong tim thay!\n");
    }

    /* Test hàm (d) delnode: Xóa phần tử 20 vừa tìm được */
    if (target != NULL) {
        printf("\nTien hanh xoa phan tu 20...\n");
        head = delnode(head, target);
        display(head); /* In lại để kiểm tra */
    }

    /* Test trường hợp đặc biệt của (d): Xóa phần tử đứng đầu (10) */
    printf("\nTien hanh xoa phan tu head (10)...\n");
    head = delnode(head, head);
    display(head);

    /* Test hàm (e) freelist: Dọn dẹp trước khi thoát chương trình */
    printf("\nDon dep bo nho...\n");
    freelist(head);
    head = NULL; /* An toàn tối đa: Đặt lại head về NULL sau khi xóa sạch */

    return 0;
}