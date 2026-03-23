#include <stdio.h>
#include <stdlib.h>

/* Cấu trúc của một nút trên Cây Nhị Phân */
struct tnode {
    int data;
    struct tnode* left;
    struct tnode* right;
};

/* (a) talloc: Cấp phát bộ nhớ cho một nút mới */
struct tnode* talloc(int data) {
    struct tnode* p = (struct tnode*)malloc(sizeof(struct tnode));
    if (p != NULL) {
        p->data = data;
        p->left = NULL;  /* Ban đầu chưa có nhánh con trái */
        p->right = NULL; /* Ban đầu chưa có nhánh con phải */
    }
    return p;
}

/* (b) addnode: Đưa phần tử mới vào đúng vị trí trên cây */
struct tnode* addnode(struct tnode* root, int data) {
    /* Điều kiện dừng đệ quy: Nếu chạm đến đáy cây (NULL), tạo nút mới ở đây */
    if (root == NULL) {
        return talloc(data);
    }

    /* Đệ quy: So sánh dữ liệu để quyết định rẽ trái hay rẽ phải */
    if (data < root->data) {
        /* Nhỏ hơn sếp -> Đẩy sang phòng bên trái */
        root->left = addnode(root->left, data);
    } else {
        /* Lớn hơn hoặc bằng sếp -> Đẩy sang phòng bên phải */
        root->right = addnode(root->right, data);
    }
    
    return root; /* Trả về nút hiện tại để duy trì kết nối cây */
}

/* (c) preorder: Duyệt Tiền tự (Gốc -> Trái -> Phải) */
void preorder(struct tnode* root) {
    if (root != NULL) {
        printf("%d ", root->data);     /* 1. Thăm Gốc */
        preorder(root->left);          /* 2. Càn quét nhánh Trái */
        preorder(root->right);         /* 3. Càn quét nhánh Phải */
    }
}

/* (d) inorder: Duyệt Trung tự (Trái -> Gốc -> Phải) */
void inorder(struct tnode* root) {
    if (root != NULL) {
        inorder(root->left);           /* 1. Càn quét nhánh Trái (Lấy các số nhỏ nhất) */
        printf("%d ", root->data);     /* 2. Thăm Gốc */
        inorder(root->right);          /* 3. Càn quét nhánh Phải (Lấy các số lớn hơn) */
    }
}

/* (e) deltree: Giải phóng bộ nhớ toàn bộ cây và đếm số lượng (Dùng Hậu tự: Trái -> Phải -> Gốc) */
int deltree(struct tnode* root) {
    if (root == NULL) {
        return 0; /* Cây rỗng hoặc đã chạm đáy, không xóa gì cả */
    }

    /* Đệ quy đếm và xóa từ dưới lên trên */
    int count_left = deltree(root->left);   /* Xóa sạch nhánh trái */
    int count_right = deltree(root->right); /* Xóa sạch nhánh phải */
    
    free(root); /* Gỡ bom (xóa) nút Gốc hiện tại */
    
    /* Tổng số nút bị xóa = nhánh trái + nhánh phải + 1 (chính nó) */
    return count_left + count_right + 1;
}

/* (f) Hàm chạy thử nghiệm (Test code) */
int main() {
    struct tnode* root = NULL; /* Khởi tạo cây trống */

    /* Thêm các phần tử theo đúng thứ tự đề bài yêu cầu: 3, 1, 0, 2, 8, 6, 5, 9 */
    int data_array[] = {3, 1, 0, 2, 8, 6, 5, 9};
    int n = sizeof(data_array) / sizeof(data_array[0]);

    printf("Dang them cac phan tu vao cay: ");
    for (int i = 0; i < n; i++) {
        root = addnode(root, data_array[i]);
        printf("%d ", data_array[i]);
    }
    printf("\n\n");

    /* Test (c): Duyệt Tiền tự */
    printf("Duyet Tien tu (Pre-order): \n-> ");
    preorder(root);
    printf("\n\n");

    /* Test (d): Duyệt Trung tự */
    printf("Duyet Trung tu (In-order - Tu dong sap xep tang dan): \n-> ");
    inorder(root);
    printf("\n\n");

    /* Test (e): Xóa cây và đếm số lượng */
    printf("Dang tien hanh chat cay, giai phong bo nho...\n");
    int deleted_nodes = deltree(root);
    root = NULL; /* An toàn tối đa */
    
    printf("Tong so nut da bi xoa: %d\n", deleted_nodes);

    return 0;
}