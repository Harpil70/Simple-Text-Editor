#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char* line;
    struct Node* prev;
    struct Node* next;
} Node;

typedef struct TextEditorBuffer {
    Node* head;
    Node* tail;
    int size;
} TextEditorBuffer;

Node* create_node(char* text) {
    Node* node = (Node*)malloc(sizeof(Node));
    if (node == NULL) {
        return NULL;
    }
    node->line = (char*)malloc(strlen(text) + 1);
    if (node->line == NULL) {
        free(node);
        return NULL;
    }
    strcpy(node->line, text);
    node->prev = NULL;
    node->next = NULL;
    return node;
}

void insert_after(TextEditorBuffer* buffer, int line_num, char* text) {
    Node* new_node = create_node(text);
    if (new_node == NULL) return;

    if (buffer->size == 0 || line_num == 0) {
        new_node->next = buffer->head;
        if (buffer->head != NULL) buffer->head->prev = new_node;
        buffer->head = new_node;
        if (buffer->tail == NULL) buffer->tail = new_node;
    } else {
        Node* current = buffer->head;
        for (int i = 1; i < line_num && current!=NULL; i++) {
            current = current->next;
        }
        if (current == NULL) { 
            buffer->tail->next = new_node;
            new_node->prev = buffer->tail;
            buffer->tail = new_node;
        } else {
            new_node->next = current->next;
            new_node->prev = current;
            if (current->next != NULL) {
                current->next->prev = new_node;
            } else {
                buffer->tail = new_node;
            }
            current->next = new_node;
        }
    }
    buffer->size++;
}

void delete_line(TextEditorBuffer* buffer, int line_num) {
    if (line_num < 1 || line_num > buffer->size) {
        printf("Invalid line number %d. Valid range: 1 to %d\n", line_num, buffer->size);
        return;
    }
    Node* current = buffer->head;
    for (int i = 1; i < line_num; i++) {
        current = current->next;
    }
    if (current->prev!=NULL) {
        current->prev->next = current->next;
    } else {
        buffer->head = current->next;
    }
    if (current->next!=NULL) {
        current->next->prev = current->prev;
    } else {
        buffer->tail = current->prev;
    }
    free(current->line);
    free(current);
    buffer->size--;
}

void display_buffer(TextEditorBuffer* buffer) {
    if (buffer->size == 0) {
        printf("Buffer is empty\n");
        return;
    }
    Node* current = buffer->head;
    for (int i = 1; current!=NULL; i++) {
        printf("Line %d: %s\n", i, current->line);
        current = current->next;
    }
}

void read_line(char* buffer, int max_length) {
    fgets(buffer, max_length, stdin);
    int len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    }
}

int main() {
    TextEditorBuffer buffer;
    buffer.head = NULL;
    buffer.tail = NULL;
    buffer.size = 0;
    int choice, line_num;
    char line_text[100];

    printf("Simple Text Editor Buffer\n");
    printf("------------------------\n");

    while (1) {
        printf("\nMenu:\n");
        printf("1. Insert line\n");
        printf("2. Delete line\n");
        printf("3. Display buffer\n");
        printf("4. Exit\n");
        printf("Enter choice (1-4): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter line number to insert after (0 to insert at start, >%d to append): ", buffer.size);
                scanf("%d", &line_num);
                getchar();
                printf("Enter line text: ");
                read_line(line_text, 100);
                insert_after(&buffer, line_num, line_text);
                printf("Line inserted.\n");
                display_buffer(&buffer);
                break;

            case 2:
                printf("Enter line number to delete (1 to %d): ", buffer.size);
                scanf("%d", &line_num);
                getchar();
                delete_line(&buffer, line_num);
                printf("Line deleted.\n");
                display_buffer(&buffer);
                break;

            case 3:
                printf("Current buffer contents:\n");
                display_buffer(&buffer);
                break;

            case 4:
                return 0;

            default:
                printf("Invalid choice. Please enter 1-4.\n");
        }
    }
    
    return 0;
}