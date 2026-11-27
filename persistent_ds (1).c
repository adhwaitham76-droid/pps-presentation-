#include <stdio.h>
#include <stdlib.h>

#define MAXV 100

typedef struct Node {
    int data;
    struct Node *next;
} Node;

/* Each entry stores the head pointer of one immutable version. */
static Node *versions[MAXV] = { NULL };
static int versionCount = 1; /* Version 0 is initially an empty list. */

/* Read an integer safely. Returns 1 on success and 0 on invalid input/EOF. */
static int readInt(const char *prompt, int *value) {
    int ch;
    printf("%s", prompt);
    if (scanf("%d", value) != 1) {
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* Discard the rest of the invalid input line. */
        }
        printf("Invalid input. Please enter an integer.\n");
        return 0;
    }
    return 1;
}

/* Count the nodes in a version. */
static int listLength(const Node *p) {
    int length = 0;
    while (p != NULL) {
        ++length;
        p = p->next;
    }
    return length;
}

/* Allocate a node. The supplied next pointer may refer to shared old nodes. */
static Node *makeNode(int value, Node *next) {
    Node *node = (Node *)malloc(sizeof(*node));
    if (node == NULL) {
        fprintf(stderr, "Error: memory allocation failed.\n");
        return NULL;
    }
    node->data = value;
    node->next = next;
    return node;
}

/* Free only a newly copied, private prefix after an allocation failure. */
static void freePrivateList(Node *head) {
    while (head != NULL) {
        Node *next = head->next;
        free(head);
        head = next;
    }
}

/*
 * Copy exactly count nodes from source.
 * On success, head and tail describe the copied prefix; the return value
 * is the first unchanged node, which can safely be shared by versions.
 * On failure, the partial copy is freed and *ok is set to 0.
 */
static Node *copyPrefix(const Node *source, int count,
                        Node **head, Node **tail, int *ok) {
    int i;
    *head = NULL;
    *tail = NULL;
    *ok = 1;

    for (i = 0; i < count; ++i) {
        Node *copy;
        if (source == NULL) { /* Defensive check; callers validate positions. */
            *ok = 0;
            freePrivateList(*head);
            *head = NULL;
            *tail = NULL;
            return NULL;
        }

        copy = makeNode(source->data, NULL);
        if (copy == NULL) {
            *ok = 0;
            freePrivateList(*head);
            *head = NULL;
            *tail = NULL;
            return NULL;
        }

        if (*head == NULL) {
            *head = copy;
        } else {
            (*tail)->next = copy;
        }
        *tail = copy;
        source = source->next;
    }

    return (Node *)source;
}

static int validVersion(int version) {
    return version >= 0 && version < versionCount;
}

/* Insert value at 1-based position pos, creating a new version. */
static void insertVersion(int version, int pos, int value) {
    Node *newHead, *tail, *suffix, *newNode;
    int ok;
    int length;

    if (!validVersion(version)) {
        printf("Version %d does not exist.\n", version);
        return;
    }
    if (versionCount >= MAXV) {
        printf("Maximum number of versions (%d) reached.\n", MAXV);
        return;
    }

    length = listLength(versions[version]);
    if (pos < 1 || pos > length + 1) {
        printf("Invalid position. Valid insertion positions are 1 to %d.\n",
               length + 1);
        return;
    }

    suffix = copyPrefix(versions[version], pos - 1,
                        &newHead, &tail, &ok);
    if (!ok) {
        return;
    }

    newNode = makeNode(value, suffix);
    if (newNode == NULL) {
        freePrivateList(newHead);
        return;
    }

    if (tail == NULL) {
        newHead = newNode;
    } else {
        tail->next = newNode;
    }

    versions[versionCount] = newHead;
    printf("Insertion successful. New version: %d\n", versionCount);
    ++versionCount;
}

/* Delete the node at 1-based position pos, creating a new version. */
static void deleteVersion(int version, int pos) {
    Node *newHead, *tail, *deletedNode, *sharedSuffix;
    int ok;
    int length;

    if (!validVersion(version)) {
        printf("Version %d does not exist.\n", version);
        return;
    }
    if (versionCount >= MAXV) {
        printf("Maximum number of versions (%d) reached.\n", MAXV);
        return;
    }

    length = listLength(versions[version]);
    if (pos < 1 || pos > length) {
        printf("Invalid position. Valid deletion positions are 1 to %d.\n",
               length);
        return;
    }

    deletedNode = copyPrefix(versions[version], pos - 1,
                             &newHead, &tail, &ok);
    if (!ok) {
        return;
    }

    /* Skip the node at pos. The remaining suffix is shared with old versions. */
    sharedSuffix = deletedNode->next;
    if (tail == NULL) {
        newHead = sharedSuffix;
    } else {
        tail->next = sharedSuffix;
    }

    versions[versionCount] = newHead;
    printf("Deletion successful. New version: %d\n", versionCount);
    ++versionCount;
}

static void searchVersion(int version, int key) {
    const Node *current;
    int position = 1;
    int found = 0;

    if (!validVersion(version)) {
        printf("Version %d does not exist.\n", version);
        return;
    }

    current = versions[version];
    while (current != NULL) {
        if (current->data == key) {
            printf("Value %d found at position %d.\n", key, position);
            found = 1;
        }
        current = current->next;
        ++position;
    }

    if (!found) {
        printf("Value %d was not found in version %d.\n", key, version);
    }
}

static void displayVersion(int version) {
    const Node *current;

    if (!validVersion(version)) {
        printf("Version %d does not exist.\n", version);
        return;
    }

    printf("Version %d: ", version);
    current = versions[version];
    if (current == NULL) {
        printf("EMPTY");
    } else {
        while (current != NULL) {
            printf("%d", current->data);
            current = current->next;
            printf(current != NULL ? " -> " : "");
        }
    }
    printf(" -> NULL\n");
}

static void displayAllVersions(void) {
    int i;
    printf("\n========== ALL VERSIONS ==========\n");
    for (i = 0; i < versionCount; ++i) {
        displayVersion(i);
    }
    printf("==================================\n");
}

int main(void) {
    int choice, version, position, value;

    printf("Persistent Singly Linked List Simulation\n");
    printf("Version 0 is initially an empty list.\n");

    for (;;) {
        printf("\n============= MAIN MENU =============\n");
        printf("1. Insert into a version\n");
        printf("2. Delete from a version\n");
        printf("3. Search in a version\n");
        printf("4. Display one version\n");
        printf("5. Display all versions\n");
        printf("0. Exit\n");
        printf("=====================================\n");

        if (!readInt("Enter your choice: ", &choice)) {
            break;
        }

        switch (choice) {
            case 1:
                if (!readInt("Enter source version: ", &version) ||
                    !readInt("Enter insertion position (1-based): ", &position) ||
                    !readInt("Enter value to insert: ", &value)) {
                    return 1;
                }
                insertVersion(version, position, value);
                break;

            case 2:
                if (!readInt("Enter source version: ", &version) ||
                    !readInt("Enter deletion position (1-based): ", &position)) {
                    return 1;
                }
                deleteVersion(version, position);
                break;

            case 3:
                if (!readInt("Enter source version: ", &version) ||
                    !readInt("Enter value to search: ", &value)) {
                    return 1;
                }
                searchVersion(version, value);
                break;

            case 4:
                if (!readInt("Enter version number: ", &version)) {
                    return 1;
                }
                displayVersion(version);
                break;

            case 5:
                displayAllVersions();
                break;

            case 0:
                printf("Program terminated.\n");
                return 0;

            default:
                printf("Invalid menu choice. Please select 0 to 5.\n");
        }
    }

    return 1;
}
