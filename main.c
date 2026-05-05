#include <stdio.h>
#include <stdlib.h>

/*
This is the code for an Honors Contract for COSC-1310 for Spring 2026, regarding
coding with Linked Lists, an essential part of organizing data.

Available on GitHub, along with documentation, via:
https://github.com/JCodeImations/Honors-Contract-Code-Spring-2026?tab=MIT-1-ov-file
*/

// Functions + Structures needed for Linked List + Features.
// Important function for defining nodes for linked list (LL).
struct Node {
    int var;
    struct Node *next;
    struct Node *prev;
// This lets us go both ways in the list via pointers if we want, making it doubly linked.
};

// This defines the function for creating new nodes for our linked list as needed.
struct Node* NodeMaker(int var) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
        if (newNode == NULL) {return NULL; }
    newNode->var = var; newNode->next = NULL; newNode->prev = NULL;
    return newNode;
}

// This creates a simple way of inserting the new node, at the start.
void AddStartNode(struct Node **head, int var) {
    struct Node *newNode = NodeMaker(var);
    newNode->next = *head;
    newNode->prev = NULL;
    if (*head != NULL) {(*head)->prev = newNode; }
    *head = newNode;
} // Double pointer used so that we can change what it points to more flexibly.

// This is another way, this time at the end of the list.
void AddEndNode(struct Node **head, int var) {
    struct Node *newNode = NodeMaker(var);
// Checks if we need to change what it points to.
if (*head == NULL) {
    *head = newNode;
    return;
}
// This adjusts the pointers of the rest of the Linked List.
struct Node *current = *head;
    while (current->next != NULL) {
        current = current->next;  }
current->next = newNode;
newNode->prev = current;
}

// This gets rid of a node in our linked list.
void NodeRemover(struct Node **head, int var) {
if (*head == NULL) return;

// This is what runs when we delete the head in our program.
if ((*head)->var == var) {
    struct Node *temp = *head;
    *head = (*head)->next;
    free(temp);
    return;
}

// This searches for the node
struct Node *current = *head;
while (current->next != NULL) {
    if (current->next->var == var) {
        struct Node *temp = current->next;
        current->next = temp->next;
        free(temp);
        return;
        }
    current = current->next;
} }

// Displays Linked List.
void displayLinkList(struct Node *head) {
    struct Node *current = head;
    printf("Now Displaying Linked List... \n\n");
    while (current != NULL) {
        printf("[%d] -> ", current->var);
        current = current->next;
    } printf("NULL\n"); // Signals end of printed out linked list.
}

// Like the regular linked list printout function, but in reverse.
void reverseDisplayLinkList(struct Node *head) {
    if (head == NULL) return;
struct Node *current = head;
// Unlike before, we start from the end.
printf("Now Displaying Reversed Linked List... \n\n");
    while (current != NULL && current->next != NULL) {
        current = current->next; }
// Now we go the other way using the prev pointer.
    while (current != NULL) {
        printf("[%d] -> ", current->var);
        current = current->prev;
    } printf("NULL\n"); // Ends the linked list printout.
}

// And this is what we use for freeing up the memory once we are finished with our Linked List.
void freeList(struct Node *head) {
struct Node *current = head;
while (current != NULL) {
    struct Node *element = current;
    current = current->next;
    free(element);
} }


// Starting the main code that the program runs.
int main() {    printf("Initializing Linked List Program... \n\n");

// Variables for menu later.
struct Node *userMadeList = NULL; // For user-made linked list.
int operation = 0; int user_operation = 0; int variable;
// user_operation for when user creates their own linked list.

// One of 2 Linked Lists User can Access (Pre-Defined LL)
struct Node *preWrittenLinkList = NULL; // Adds New LL
/*  We use AddEndNode so that the nodes are added in sequential order (1, 2, 3, etc.)
After the first node, the second one is placed after the first one (at the end).    */
AddEndNode(&preWrittenLinkList, 4);
AddEndNode(&preWrittenLinkList, 9);
AddEndNode(&preWrittenLinkList, 15);
AddEndNode(&preWrittenLinkList, 17);
AddEndNode(&preWrittenLinkList, 38);
AddEndNode(&preWrittenLinkList, 46);
AddEndNode(&preWrittenLinkList, 52);

// This runs the program as long as the user wants, until they choose to end program.
do {
// Prompts user for a decision on what to do.
printf("Please enter a number to select an option for what to run for the linked list program...\n\
(Note: Do not enter characters. Enter numbers only.)\n\n");
printf("> 1.) Print out Pre-Written Linked List (Forwards)\n\
> 2.) Print out Pre-Written Linked List (in Reverse) \n\
> 3.) Create/View/Edit Linked List \n\
> 4.) Exit Program\n\n > ");
scanf("%d", &operation); printf("\n");
// Detects what option user enters via scanf().

// When the user picks an option, this is what runs.
if (operation == 1) {
// Thanks to functions, we just call the function to print it out.
    printf("[Option 1] selected. Printing out linked list in normal order...\n\n");
    displayLinkList(preWrittenLinkList);
    printf("\n Output complete! Returning to main menu... \n\n");
}
else if (operation == 2) { // Prints it out, just like Option 1.
    printf("[Option 2] selected. Printing out linked list in reverse order...\n\n");
    reverseDisplayLinkList(preWrittenLinkList);
    printf("\n Output complete! Returning to main menu... \n\n");
}
else if (operation == 3) {
    printf("[Option 3] selected. Moving to using user-generated linked list...\n\n\
This part of the program allows the user to create + edit their own linked list.\n");
    do{
    // Prompts user for a decision on what to do.
    printf("Please select an option for the user-generated linked list program...\n\
(Note: Do not enter characters. Enter numbers only.)\n\n");
    printf("> 1.) Add new node at beginning\n\
> 2.) Add new node at end of list \n\
> 3.) Remove Node \n\
> 4.) Display List (Normal Order)\n\
> 5.) Display List (Reverse Order)\n\
> 6.) Return to Main Menu \n\n> ");
scanf("%d", &user_operation); printf("\n");
    // Detects what option user enters via scanf().

        // Same as main loop, only now we do this for the user-generated linked list.
        // Like a program within a program...
        if (user_operation == 1) { // Adds a node to the start.
            printf("[Option 1] selected. Please enter number value to add at start of your linked list: \n> ");
            scanf("%d", &variable);
            AddStartNode(&userMadeList, variable); printf("\n");
        }
        else if (user_operation == 2) { // Adds a node at the end of your list.
            printf("[Option 2] selected. Please enter number value to add at end of your linked list: \n> ");
            scanf("%d", &variable);
            AddEndNode(&userMadeList, variable); printf("\n");
        }
        else if (user_operation == 3) { // Removes a selected value from within list.
            printf("[Option 3] selected. Please enter value within your linked list to remove: ");
            scanf("%d", &variable);
            NodeRemover(&userMadeList, variable); printf("\n");
        }
        else if (user_operation == 4) { // Prints it out, nothing special.
            printf("[Option 4] selected. Printing out your linked list in normal order...\n\n");
            displayLinkList(userMadeList);
            printf("\n Output complete! Returning to program main menu... \n\n");
        }
        else if (user_operation == 5) { // Also prints it out, nothing special.
            printf("[Option 5] selected. Printing out your linked list in reverse order...\n\n");
            reverseDisplayLinkList(userMadeList);
            printf("\n Output complete! Returning to program main menu... \n\n");
        }
        // Outputs error message like main do-while loop if invalid number is entered.
        else if (user_operation != 1 && user_operation != 2 && user_operation != 3 && user_operation != 4 && user_operation != 5) {
            printf("Invalid option entered! Please enter a valid number value.\n\n"); }

    } while (user_operation != 6);

    printf("Exiting program for user-made linked list. Returning to main menu... \n\n");
} // Very big section just for Option 3.

// Outputs error message if the number isn't a valid option.
else if (operation != 1 && operation != 2 && operation != 3 && operation != 4) {
    printf("Invalid option entered! Please enter a valid number value. \n\n"); }

} while (operation != 4);

printf("\n \"Exit Program Selected\" \n| Clearing memory... |\nNow exiting program... \n ");
// This part clears the memory of what was stored within the linked lists.
freeList(preWrittenLinkList); freeList(userMadeList);

return 0;
}
