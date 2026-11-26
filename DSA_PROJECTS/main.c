
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ================= MODULE 1: HIERARCHY CREATION =================

struct Employee {
    int id;
    char name[50];
    struct Employee *left, *right;
};

struct Employee* createEmployee(int id, char name[]) {
    struct Employee* newNode = malloc(sizeof(struct Employee));

    newNode->id = id;
    strcpy(newNode->name, name);
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

// ================= MODULE 2: INSERTION AND DELETION =================

// Insert Employee
void insertEmployee(struct Employee* root, int id, char name[]) {
    struct Employee* queue[100];
    int front = 0, rear = 0;

    queue[rear++] = root;

    while (front < rear) {
        struct Employee* temp = queue[front++];

        if (temp->left == NULL) {
            temp->left = createEmployee(id, name);
            printf("Employee added successfully!\n");
            return;
        }
        else {
            queue[rear++] = temp->left;
        }

        if (temp->right == NULL) {
            temp->right = createEmployee(id, name);
            printf("Employee added successfully!\n");
            return;
        }
        else {
            queue[rear++] = temp->right;
        }
    }
}

// Delete Employee
void deleteEmployee(struct Employee* root, int id) {
    if (root == NULL) {
        printf("Tree is empty.\n");
        return;
    }

    struct Employee* queue[100];
    struct Employee* target = NULL;
    struct Employee* last = NULL;
    struct Employee* parent = NULL;

    int front = 0, rear = 0;

    queue[rear++] = root;

    while (front < rear) {
        struct Employee* temp = queue[front++];

        if (temp->id == id)
            target = temp;

        if (temp->left != NULL) {
            parent = temp;
            last = temp->left;
            queue[rear++] = temp->left;
        }

        if (temp->right != NULL) {
            parent = temp;
            last = temp->right;
            queue[rear++] = temp->right;
        }
    }

    if (target == NULL) {
        printf("Employee not found.\n");
        return;
    }

    if (last == NULL) {
        printf("Cannot delete the only employee.\n");
        return;
    }

    target->id = last->id;
    strcpy(target->name, last->name);

    if (parent->left == last)
        parent->left = NULL;
    else
        parent->right = NULL;

    free(last);

    printf("Employee deleted successfully!\n");
}

// ================= MODULE 3: TREE TRAVERSALS =================

// Preorder: Root, Left, Right
void preorder(struct Employee* root) {
    if (root == NULL)
        return;

    printf("%d - %s\n", root->id, root->name);
    preorder(root->left);
    preorder(root->right);
}

// Inorder: Left, Root, Right
void inorder(struct Employee* root) {
    if (root == NULL)
        return;

    inorder(root->left);
    printf("%d - %s\n", root->id, root->name);
    inorder(root->right);
}

// Postorder: Left, Right, Root
void postorder(struct Employee* root) {
    if (root == NULL)
        return;

    postorder(root->left);
    postorder(root->right);
    printf("%d - %s\n", root->id, root->name);
}

// Level-order Traversal
void levelorder(struct Employee* root) {
    if (root == NULL)
        return;

    struct Employee* queue[100];
    int front = 0, rear = 0;

    queue[rear++] = root;

    while (front < rear) {
        struct Employee* temp = queue[front++];

        printf("%d - %s\n", temp->id, temp->name);

        if (temp->left != NULL)
            queue[rear++] = temp->left;

        if (temp->right != NULL)
            queue[rear++] = temp->right;
    }
}

// ================= MODULE 4: ANALYSIS =================

// Search Employee
struct Employee* search(struct Employee* root, int id) {
    if (root == NULL)
        return NULL;

    if (root->id == id)
        return root;

    struct Employee* found = search(root->left, id);

    if (found != NULL)
        return found;

    return search(root->right, id);
}

// Find Employee Level
int findLevel(struct Employee* root, int id, int level) {
    if (root == NULL)
        return 0;

    if (root->id == id)
        return level;

    int result = findLevel(root->left, id, level + 1);

    if (result != 0)
        return result;

    return findLevel(root->right, id, level + 1);
}

// Find Tree Height
int height(struct Employee* root) {
    if (root == NULL)
        return 0;

    int leftHeight = height(root->left);
    int rightHeight = height(root->right);

    if (leftHeight > rightHeight)
        return leftHeight + 1;

    return rightHeight + 1;
}

// Count Leaf Employees
int countLeaves(struct Employee* root) {
    if (root == NULL)
        return 0;

    if (root->left == NULL && root->right == NULL)
        return 1;

    return countLeaves(root->left) +
           countLeaves(root->right);
}

// ================= MAIN FUNCTION =================

int main() {
    int choice, id, level;
    char name[50];

    // Create Root Employee
    printf("Enter CEO ID: ");
    scanf("%d", &id);

    printf("Enter CEO Name: ");
    scanf(" %[^\n]", name);

    struct Employee* root = createEmployee(id, name);

    do {
        printf("\n===== EMPLOYEE HIERARCHY MANAGEMENT =====\n");
        printf("1. Add Employee\n");
        printf("2. Delete Employee\n");
        printf("3. Preorder Traversal\n");
        printf("4. Inorder Traversal\n");
        printf("5. Postorder Traversal\n");
        printf("6. Level-order Traversal\n");
        printf("7. Search Employee\n");
        printf("8. Find Employee Level\n");
        printf("9. Find Tree Height\n");
        printf("10. Count Leaf Employees\n");
        printf("0. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {

            // Module 2
            case 1:
                printf("Enter Employee ID: ");
                scanf("%d", &id);

                printf("Enter Employee Name: ");
                scanf(" %[^\n]", name);

                insertEmployee(root, id, name);
                break;

            case 2:
                printf("Enter Employee ID to delete: ");
                scanf("%d", &id);

                deleteEmployee(root, id);
                break;

            // Module 3
            case 3:
                printf("\nPreorder Traversal:\n");
                preorder(root);
                break;

            case 4:
                printf("\nInorder Traversal:\n");
                inorder(root);
                break;

            case 5:
                printf("\nPostorder Traversal:\n");
                postorder(root);
                break;

            case 6:
                printf("\nLevel-order Traversal:\n");
                levelorder(root);
                break;

            // Module 4
            case 7:
                printf("Enter Employee ID to search: ");
                scanf("%d", &id);

                if (search(root, id) != NULL)
                    printf("Employee found!\n");
                else
                    printf("Employee not found!\n");
                break;

            case 8:
                printf("Enter Employee ID: ");
                scanf("%d", &id);

                level = findLevel(root, id, 1);

                if (level != 0)
                    printf("Employee Level: %d\n", level);
                else
                    printf("Employee not found!\n");
                break;

            case 9:
                printf("Tree Height: %d\n", height(root));
                break;

            case 10:
                printf("Leaf Employees: %d\n", countLeaves(root));
                break;

            case 0:
                printf("Program ended.\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 0);

    return 0;
}
