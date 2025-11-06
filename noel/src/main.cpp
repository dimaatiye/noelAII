#include "raylib.h"
#include "resource_dir.h"
#include <vector>
#include <string>

enum AppState { STATE_ENTER_NAME, STATE_TOPIC_SELECTION, STATE_SHOW_DEFINITION };
enum Topic { TOPIC_NONE, TOPIC_LINKED_LIST, TOPIC_BINARY_TREE, TOPIC_ARRAY };

// Simple button check
bool IsButtonClicked(Rectangle bounds) {
    return CheckCollisionPointRec(GetMousePosition(), bounds) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
}

// Linked list node
struct Node { //ARRAY
    int value;
    Rectangle rect;
};

// Binary tree node
struct TreeNode {
    int value;
    Rectangle rect;

    TreeNode* left = nullptr;
    TreeNode* right = nullptr;
    float x, y; // for drawing
};

// Insert into BST
// Insert into BST correctly (no duplicates)
TreeNode* InsertTreeNode(TreeNode* root, int val) {
    if (!root) {
        TreeNode* node = new TreeNode;
        node->value = val;
        node->left = node->right = nullptr;
        node->x = 640; // initial root position
        node->y = 400;
        return node;
    }

    if (val < root->value) {
        // Go left if smaller
        root->left = InsertTreeNode(root->left, val);
    }
    else if (val > root->value) {
        // Go right if greater
        root->right = InsertTreeNode(root->right, val);
    }
    else {
        // Duplicate value — do NOT insert
        DrawText("Value already exists!", 1000, 50, 20, RED);
    }

    return root;
}


// Draw BST recursively
TreeNode* DrawTree(TreeNode* node, float parentX = -1, float parentY = -1, float offsetX = 200, float offsetY = 80) {
    if (!node) return nullptr;
    TreeNode* clickedNode = nullptr;

    if (parentX >= 0 && parentY >= 0)
        DrawLineEx({ parentX, parentY }, { node->x, node->y }, 2, BLACK);

    node->rect = { node->x - 30, node->y - 20, 60, 40 };

    // Highlight if hovered
    bool hovered = CheckCollisionPointRec(GetMousePosition(), node->rect);
    Color nodeColor = hovered ? SKYBLUE : LIGHTGRAY;

    DrawRectangleRec(node->rect, nodeColor);
    DrawRectangleLinesEx(node->rect, 2, BLACK);
    DrawText(TextFormat("%d", node->value), node->x - 10, node->y - 10, 20, BLACK);

    // Check for click
    if (hovered && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        clickedNode = node;
    }

    // Update child positions
    if (node->left) node->left->x = node->x - offsetX, node->left->y = node->y + offsetY;
    if (node->right) node->right->x = node->x + offsetX, node->right->y = node->y + offsetY;

    // Recursively check children
    TreeNode* leftClicked = DrawTree(node->left, node->x, node->y, offsetX * 0.5f, offsetY);
    TreeNode* rightClicked = DrawTree(node->right, node->x, node->y, offsetX * 0.5f, offsetY);

    if (leftClicked) clickedNode = leftClicked;
    if (rightClicked) clickedNode = rightClicked;

    return clickedNode;
}

void DeleteTree(TreeNode* node) {
    if (!node) return;
    DeleteTree(node->left);
    DeleteTree(node->right);
    delete node;
}

int main() {
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);
    InitWindow(1280, 800, "Learning Linked Lists and Binary Trees Game");
    SearchAndSetResourceDir("resources");

    AppState currentState = STATE_ENTER_NAME;
    Topic selectedTopic = TOPIC_NONE;

    char name[64] = "\0";
    int letterCount = 0;
    bool inputActive = false;

    std::vector<Node> linkedList;
    int nextValue = 1;

    // Traversal animation variables
    int traverseIndex = -1;
    float traverseTimer = 0.0f;
    bool isTraversing = false;

    static int searchValue = 1;
    static bool searchActive = false;
    static float searchTimer = 0.0f;


    // Binary tree variables
    static TreeNode* root = nullptr;
    static int selectedValue = 1;
    TreeNode* selectedNode = nullptr;
    static int addValue = 1;


    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();

        if (currentState == STATE_ENTER_NAME) {
            ClearBackground(RAYWHITE);
            DrawText("Enter your name:", 220, 150, 40, MAROON);
            Rectangle inputBox = { 200, 220, 400, 60 };

            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
                inputActive = CheckCollisionPointRec(GetMousePosition(), inputBox);

            DrawRectangleRec(inputBox, inputActive ? SKYBLUE : LIGHTGRAY);
            DrawRectangleLinesEx(inputBox, inputActive ? 4 : 2, inputActive ? ORANGE : GRAY);
            DrawText(name, inputBox.x + 10, inputBox.y + 15, 40, BLACK);

            if (inputActive) {
                int key = GetCharPressed();
                while (key > 0) {
                    if ((key >= 32) && (key <= 125) && (letterCount < 63)) {
                        name[letterCount++] = (char)key;
                        name[letterCount] = '\0';
                    }
                    key = GetCharPressed();
                }
                if (IsKeyPressed(KEY_BACKSPACE) && letterCount > 0) {
                    letterCount--;
                    name[letterCount] = '\0';
                }
            }

            Rectangle nextButton = { 300, 320, 200, 60 };
            DrawRectangleRec(nextButton, PURPLE);
            DrawText("Continue", nextButton.x + 45, nextButton.y + 15, 30, YELLOW);
            if (IsButtonClicked(nextButton) && letterCount > 0) {
                currentState = STATE_TOPIC_SELECTION;
            }
        }
        else if (currentState == STATE_TOPIC_SELECTION) {
            ClearBackground(SKYBLUE);
            DrawText(TextFormat("Welcome, %s!", name), 200, 100, 40, DARKBLUE);
            DrawText("Choose a topic to explore:", 200, 160, 30, DARKPURPLE);

            Rectangle btnLinkedList = { 300, 230, 200, 60 };
            Rectangle btnBinaryTrees = { 300, 310, 200, 60 };
            Rectangle btnArrays = { 300, 390, 200, 60 };

            DrawRectangleRec(btnLinkedList, RED);
            DrawText("Linked Lists", btnLinkedList.x + 40, btnLinkedList.y + 15, 25, WHITE);
            DrawRectangleRec(btnBinaryTrees, GREEN);
            DrawText("Binary Trees", btnBinaryTrees.x + 35, btnBinaryTrees.y + 15, 25, WHITE);
            DrawRectangleRec(btnArrays, ORANGE);
            DrawText("Arrays", btnArrays.x + 70, btnArrays.y + 15, 25, WHITE);

            if (IsButtonClicked(btnLinkedList)) {
                selectedTopic = TOPIC_LINKED_LIST;
                currentState = STATE_SHOW_DEFINITION;
                linkedList.clear();
                nextValue = 1;
                traverseIndex = -1;
                isTraversing = false;
            }
            if (IsButtonClicked(btnBinaryTrees)) {
                selectedTopic = TOPIC_BINARY_TREE;
                currentState = STATE_SHOW_DEFINITION;
                root = nullptr; // Reset tree
                selectedValue = 1;
            }
            if (IsButtonClicked(btnArrays)) {
                selectedTopic = TOPIC_ARRAY;
                currentState = STATE_SHOW_DEFINITION;
            }
        }
        else if (currentState == STATE_SHOW_DEFINITION) {
            ClearBackground(LIGHTGRAY);

            if (selectedTopic == TOPIC_LINKED_LIST) {
                DrawText("Topic: Linked Lists", 220, 80, 40, DARKBLUE);
                DrawText("A linked list stores elements (nodes) connected with pointers.", 100, 140, 24, BLACK);
                DrawText("Try adding, deleting, or traversing nodes to learn how it works!", 100, 170, 22, DARKPURPLE);

                // Buttons
                Rectangle addStartButton = { 100, 220, 120, 50 };
                Rectangle addMiddleButton = { 230, 220, 150, 50 };
                Rectangle addEndButton = { 390, 220, 120, 50 };
                Rectangle delButton = { 520, 220, 150, 50 };
                Rectangle travButton = { 680, 220, 150, 50 };
                Rectangle backButton = { 100, 700, 150, 50 };
                Rectangle searchBtn = { 840, 220, 120, 50 };
                Rectangle valueInc = { 970, 220, 50, 50 };
                Rectangle valueDec = { 1030, 220, 50, 50 };
                Rectangle addValInc = { 1200, 280, 40, 40 };
                Rectangle addValDec = { 1250, 280, 40, 40 };

                DrawRectangleRec(addValInc, SKYBLUE);
                DrawText("+", addValInc.x + 10, addValInc.y + 5, 25, BLACK);
                DrawRectangleRec(addValDec, SKYBLUE);
                DrawText("-", addValDec.x + 10, addValDec.y + 5, 25, BLACK);
                DrawText(TextFormat("Add Value: %d", addValue), 1060, 290, 20, BLACK);

                DrawRectangleRec(addStartButton, GREEN); DrawText("Add Start", addStartButton.x + 10, addStartButton.y + 15, 20, WHITE);
                DrawRectangleRec(addMiddleButton, BLUE); DrawText("Add Middle", addMiddleButton.x + 10, addMiddleButton.y + 15, 20, WHITE);
                DrawRectangleRec(addEndButton, DARKGREEN); DrawText("Add End", addEndButton.x + 20, addEndButton.y + 15, 20, WHITE);
                DrawRectangleRec(delButton, RED); DrawText("Delete Node", delButton.x + 15, delButton.y + 15, 20, WHITE);
                DrawRectangleRec(travButton, ORANGE); DrawText("Traverse", travButton.x + 35, travButton.y + 15, 20, WHITE);
                DrawRectangleRec(backButton, PURPLE); DrawText("Back", backButton.x + 50, backButton.y + 15, 20, YELLOW);
                DrawRectangleRec(searchBtn, PINK);
                DrawText("Search", searchBtn.x + 20, searchBtn.y + 15, 20, WHITE);
                DrawRectangleRec(valueInc, SKYBLUE);
                DrawText("+", valueInc.x + 15, valueInc.y + 10, 25, BLACK);
                DrawRectangleRec(valueDec, SKYBLUE);
                DrawText("-", valueDec.x + 20, valueDec.y + 10, 25, BLACK);
                DrawText(TextFormat("Value: %d", searchValue), 1100, 230, 20, BLACK);

                // Add node interactions
               
                // --- Search Value Controls ---
                if (IsButtonClicked(valueInc)) searchValue++;
                if (IsButtonClicked(valueDec) && searchValue > 1) searchValue--;

                if (IsButtonClicked(addValInc)) addValue++;
                if (IsButtonClicked(addValDec) && addValue > 1) addValue--;


                // --- Search Logic ---
                if (IsButtonClicked(searchBtn)) {
                    searchActive = true;
                    searchTimer = 0.0f;
                }

                // --- Add Start ---
                if (IsButtonClicked(addStartButton) && linkedList.size() < 8) {
                    Node node; node.value = addValue;
                    node.rect = { 100, 400, 100, 60 };
                    linkedList.insert(linkedList.begin(), node);
                    for (size_t i = 1; i < linkedList.size(); i++)
                        linkedList[i].rect.x = 100 + i * 140;
                }

                // --- Add Middle ---
                if (IsButtonClicked(addMiddleButton) && linkedList.size() < 8) {
                    Node node; node.value = addValue;
                    int middleIndex = linkedList.size() / 2;
                    node.rect = { 100.0f + middleIndex * 140, 400, 100, 60 };
                    linkedList.insert(linkedList.begin() + middleIndex, node);
                    for (size_t i = middleIndex + 1; i < linkedList.size(); i++)
                        linkedList[i].rect.x = 100 + i * 140;
                }

                // --- Add End ---
                if (IsButtonClicked(addEndButton) && linkedList.size() < 8) {
                    Node node; node.value = addValue;
                    node.rect = { 100.0f + linkedList.size() * 140, 400, 100, 60 };
                    linkedList.push_back(node);
                }


                static int selectedDeleteIndex = -1; // remember which node is selected

                // Highlight the selected node if any
                for (size_t i = 0; i < linkedList.size(); i++) {
                    if (CheckCollisionPointRec(GetMousePosition(), linkedList[i].rect)) {
                        DrawRectangleLinesEx(linkedList[i].rect, 3, ORANGE);
                        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                            selectedDeleteIndex = (int)i;
                        }
                    }
                }

                // If a node is selected, outline it in orange
                if (selectedDeleteIndex >= 0 && selectedDeleteIndex < (int)linkedList.size()) {
                    DrawRectangleLinesEx(linkedList[selectedDeleteIndex].rect, 4, RED);
                    DrawText(TextFormat("Selected to delete: %d", linkedList[selectedDeleteIndex].value),
                        900, 360, 20, RED);
                }

                // When Delete Node is clicked
                if (IsButtonClicked(delButton) && !linkedList.empty()) {
                    if (selectedDeleteIndex >= 0 && selectedDeleteIndex < (int)linkedList.size()) {
                        linkedList.erase(linkedList.begin() + selectedDeleteIndex);

                        // Re-align the remaining nodes
                        for (size_t j = 0; j < linkedList.size(); j++)
                            linkedList[j].rect.x = 100 + j * 140;

                        selectedDeleteIndex = -1; // clear selection
                    }
                    else {
                        DrawText("Click a node to select it first!", 900, 390, 20, RED);
                    }
                }

                if (IsButtonClicked(travButton) && !linkedList.empty()) {
                    isTraversing = true;
                    traverseIndex = 0;
                    traverseTimer = 0.0f;
                }

                if (IsButtonClicked(backButton)) currentState = STATE_TOPIC_SELECTION;

                if (isTraversing) {
                    traverseTimer += GetFrameTime();
                    if (traverseTimer > 0.8f) {
                        traverseTimer = 0.0f;
                        traverseIndex++;
                        if (traverseIndex >= (int)linkedList.size()) {
                            traverseIndex = -1;
                            isTraversing = false;
                        }
                    }
                }

                // Draw linked list nodes
                for (size_t i = 0; i < linkedList.size(); i++) {
                    Color color = LIGHTGRAY;

                    // Traversal highlight
                    if ((int)i == traverseIndex) color = YELLOW;

                    // Search highlight (pink)
                    if (searchActive && linkedList[i].value == searchValue) color = PINK;

                    DrawRectangleRec(linkedList[i].rect, color);
                    DrawRectangleLinesEx(linkedList[i].rect, 2, BLACK);
                    DrawText(TextFormat("%d", linkedList[i].value),
                        linkedList[i].rect.x + 40, linkedList[i].rect.y + 20, 20, BLACK);

                    if (i < linkedList.size() - 1) {
                        Vector2 start = { linkedList[i].rect.x + linkedList[i].rect.width, linkedList[i].rect.y + linkedList[i].rect.height / 2 };
                        Vector2 end = { linkedList[i + 1].rect.x, linkedList[i + 1].rect.y + linkedList[i + 1].rect.height / 2 };
                        DrawLineEx(start, end, 3, BLACK);
                        DrawTriangle({ end.x - 10, end.y - 5 }, { end.x - 10, end.y + 5 }, end, BLACK);
                    }
                    // --- Manage search highlight duration ---
                    if (searchActive) {
                        searchTimer += GetFrameTime();
                        if (searchTimer > 2.0f) { // highlight lasts 2 seconds
                            searchActive = false;
                        }
                    }

                }
                int tipX = 830;
                int tipY = 620;

                DrawText("Tips:", tipX, tipY, 25, DARKGRAY);
                DrawText("- 'Add Start' inserts at beginning", tipX, tipY + 30, 20, DARKGRAY);
                DrawText("- 'Add Middle' inserts in the middle", tipX, tipY + 55, 20, DARKGRAY);
                DrawText("- 'Add End' inserts at end", tipX, tipY + 80, 20, DARKGRAY);
                DrawText("- Click a node then 'Delete Node' to remove", tipX, tipY + 105, 20, DARKGRAY);
                DrawText("- 'Traverse' highlights nodes sequentially", tipX, tipY + 130, 20, DARKGRAY);
                DrawText("- Use '+' / '-' to set a number, then Search", tipX, tipY + 155, 20, DARKGRAY);
                DrawText("- Matching nodes will turn pink!", tipX, tipY + 180, 20, DARKGRAY);

            }

            else if (selectedTopic == TOPIC_BINARY_TREE) {
                ClearBackground(LIGHTGRAY);
                DrawText("Topic: Binary Trees", 220, 80, 40, DARKBLUE);
                DrawText("Click a node to select it, then add smaller/greater values.", 100, 140, 24, BLACK);

                Rectangle addSmallerBtn = { 100, 220, 150, 50 };
                Rectangle addGreaterBtn = { 260, 220, 150, 50 };
                Rectangle backButton = { 100, 700, 150, 50 };
                Rectangle valueInc = { 420, 220, 50, 50 };
                Rectangle valueDec = { 480, 220, 50, 50 };

                DrawRectangleRec(addSmallerBtn, RED); DrawText("Add Smaller", addSmallerBtn.x + 10, addSmallerBtn.y + 15, 20, WHITE);
                DrawRectangleRec(addGreaterBtn, GREEN); DrawText("Add Greater", addGreaterBtn.x + 10, addGreaterBtn.y + 15, 20, WHITE);
                DrawRectangleRec(backButton, PURPLE); DrawText("Back", backButton.x + 50, backButton.y + 15, 20, YELLOW);

                DrawRectangleRec(valueInc, SKYBLUE); DrawText("+", valueInc.x + 15, valueInc.y + 10, 25, BLACK);
                DrawRectangleRec(valueDec, SKYBLUE); DrawText("-", valueDec.x + 20, valueDec.y + 10, 25, BLACK);
                DrawText(TextFormat("Value: %d", selectedValue), 550, 230, 20, BLACK);

                if (IsButtonClicked(valueInc)) selectedValue++;
                if (IsButtonClicked(valueDec) && selectedValue > 1) selectedValue--;

                // Draw tree and check for clicks
                TreeNode* clicked = DrawTree(root);
                if (clicked) selectedNode = clicked;

                // Highlight selected node
                if (selectedNode) {
                    DrawRectangleLinesEx(selectedNode->rect, 4, ORANGE);
                    DrawText(TextFormat("Selected: %d", selectedNode->value), 800, 230, 20, DARKBLUE);
                }
                else {
                    DrawText("Click a node to select it!", 800, 230, 20, DARKGRAY);
                }

                // Add smaller/greater logic
               // --- Add Smaller ---
                if (IsButtonClicked(addSmallerBtn)) {
                    if (!root) {
                        // No root yet — this becomes the first node
                        root = InsertTreeNode(nullptr, selectedValue);
                    }
                    else if (selectedNode) {
                        if (selectedValue < selectedNode->value) {
                            if (!selectedNode->left)
                                selectedNode->left = InsertTreeNode(nullptr, selectedValue);
                            else
                                DrawText("Left already filled!", 800, 260, 20, RED);
                        }
                        else {
                            DrawText("Value must be smaller!", 800, 260, 20, RED);
                        }
                    }
                    else {
                        DrawText("Select a node first!", 800, 260, 20, RED);
                    }
                }

                // --- Add Greater ---
                if (IsButtonClicked(addGreaterBtn)) {
                    if (!root) {
                        // No root yet — this becomes the first node
                        root = InsertTreeNode(nullptr, selectedValue);
                    }
                    else if (selectedNode) {
                        if (selectedValue > selectedNode->value) {
                            if (!selectedNode->right)
                                selectedNode->right = InsertTreeNode(nullptr, selectedValue);
                            else
                                DrawText("Right already filled!", 800, 260, 20, RED);
                        }
                        else {
                            DrawText("Value must be greater!", 800, 260, 20, RED);
                        }
                    }
                    else {
                        DrawText("Select a node first!", 800, 260, 20, RED);
                    }
                }


                if (IsButtonClicked(backButton)) {
                    currentState = STATE_TOPIC_SELECTION;
                    DeleteTree(root);
                    root = nullptr;
                    selectedNode = nullptr;
                }
            }
            else if (selectedTopic == TOPIC_ARRAY) {
                ClearBackground(RAYWHITE);
                DrawText("Topic: Arrays", 220, 80, 40, DARKBLUE);
                DrawText("Arrays store elements in contiguous memory locations.", 100, 140, 24, BLACK);
                DrawText("Try inserting, deleting, and searching elements!", 100, 170, 22, DARKPURPLE);

                static int arrayValues[8] = { 0 };
                static bool occupied[8] = { false };
                static int cellCount = 0; // how many cells currently exist

                static int selectedIndex = -1;
                static int inputValue = 1;
                static char message[128] = "";

                Rectangle addBtn = { 100, 220, 120, 50 };
                Rectangle delBtn = { 230, 220, 120, 50 };
                Rectangle searchBtn = { 360, 220, 120, 50 };
                Rectangle clearBtn = { 490, 220, 120, 50 };
                Rectangle backButton = { 100, 700, 150, 50 };
                Rectangle incVal = { 620, 220, 50, 50 };
                Rectangle decVal = { 680, 220, 50, 50 };

                DrawRectangleRec(addBtn, GREEN); DrawText("Insert", addBtn.x + 25, addBtn.y + 15, 20, WHITE);
                DrawRectangleRec(delBtn, RED); DrawText("Delete", delBtn.x + 25, delBtn.y + 15, 20, WHITE);
                DrawRectangleRec(searchBtn, ORANGE); DrawText("Search", searchBtn.x + 25, searchBtn.y + 15, 20, WHITE);
                DrawRectangleRec(clearBtn, GRAY); DrawText("Clear", clearBtn.x + 35, clearBtn.y + 15, 20, WHITE);
                DrawRectangleRec(backButton, PURPLE); DrawText("Back", backButton.x + 50, backButton.y + 15, 20, YELLOW);

                DrawRectangleRec(incVal, SKYBLUE); DrawText("+", incVal.x + 15, incVal.y + 10, 25, BLACK);
                DrawRectangleRec(decVal, SKYBLUE); DrawText("-", decVal.x + 20, decVal.y + 10, 25, BLACK);
                DrawText(TextFormat("Value: %d", inputValue), 750, 230, 20, BLACK);

                if (IsButtonClicked(incVal)) inputValue++;
                if (IsButtonClicked(decVal) && inputValue > 1) inputValue--;

                for (int i = 0; i < cellCount; i++) {
                    Rectangle cell = { 150 + i * 120, 400, 100, 100 };

                    Color fill = occupied[i] ? LIGHTGRAY : RAYWHITE;
                    if (CheckCollisionPointRec(GetMousePosition(), cell)) fill = SKYBLUE;
                    if (i == selectedIndex) fill = YELLOW;

                    DrawRectangleRec(cell, fill);
                    DrawRectangleLinesEx(cell, 3, BLACK);
                    DrawText(TextFormat("[%d]", i), cell.x + 35, cell.y + 75, 20, DARKGRAY);

                    if (occupied[i]) DrawText(TextFormat("%d", arrayValues[i]), cell.x + 40, cell.y + 35, 25, BLACK);
                    if (IsButtonClicked(cell)) selectedIndex = i;
                }

                if (IsButtonClicked(addBtn)) {
                    if (cellCount < 8) {
                        arrayValues[cellCount] = inputValue;
                        occupied[cellCount] = true;
                        snprintf(message, sizeof(message), "Inserted %d at index %d", inputValue, cellCount);
                        cellCount++;
                    }
                    else {
                        snprintf(message, sizeof(message), "Array is full! (max 8 cells)");
                    }
                }
                if (IsButtonClicked(clearBtn)) {
                    for (int i = 0; i < 8; i++) occupied[i] = false;
                    cellCount = 0;
                    snprintf(message, sizeof(message), "Array cleared!");
                }


                if (IsButtonClicked(delBtn)) {
                    if (selectedIndex >= 0 && selectedIndex < cellCount && occupied[selectedIndex]) {
                        // Shift all elements to the left from the deleted index
                        for (int i = selectedIndex; i < cellCount - 1; i++) {
                            arrayValues[i] = arrayValues[i + 1];
                            occupied[i] = occupied[i + 1];
                        }

                        // Clear the last cell
                        occupied[cellCount - 1] = false;
                        arrayValues[cellCount - 1] = 0;

                        // Decrease total count
                        cellCount--;

                        // Update message
                        snprintf(message, sizeof(message), "Deleted cell %d and shifted left", selectedIndex);

                        // Reset selection
                        if (selectedIndex >= cellCount) selectedIndex = cellCount - 1;
                    }
                    else snprintf(message, sizeof(message), "Nothing to delete here!");
                }

                // Reset highlights first if you want only current search to be highlighted
         
                if (IsButtonClicked(searchBtn)) {
                    // Reset highlights before search
                    for (int i = 0; i < 8; i++) occupied[i] = false;

                    bool found = false;
                    for (int i = 0; i < cellCount; i++) {  // only check filled cells
                        if (arrayValues[i] == inputValue) {
                            occupied[i] = true; // highlight all matches
                            found = true;
                        }
                    }

                    if (found)
                        snprintf(message, sizeof(message), "Number %d found!", inputValue);
                    else
                        snprintf(message, sizeof(message), "Value %d not found!", inputValue);
                }




                if (IsButtonClicked(clearBtn)) {
                    for (int i = 0; i < 8; i++) occupied[i] = false;
                    snprintf(message, sizeof(message), "Array cleared!");
                }

                if (IsButtonClicked(backButton)) {
                    currentState = STATE_TOPIC_SELECTION;
                    selectedIndex = -1;
                    for (int i = 0; i < 8; i++) occupied[i] = false;
                }

                DrawText("Instructions:", 900, 200, 25, DARKGRAY);
                DrawText("- Click a cell to select an index", 900, 230, 20, DARKGRAY);
                DrawText("- 'Insert' adds value at that index", 900, 255, 20, DARKGRAY);
                DrawText("- 'Delete' clears the cell", 900, 280, 20, DARKGRAY);
                DrawText("- 'Search' highlights where a value is stored", 900, 305, 20, DARKGRAY);
                DrawText("- 'Clear' resets the array", 900, 330, 20, DARKGRAY);

                if (strlen(message) > 0)
                    DrawText(message, 100, 320, 25, DARKGREEN);
             }

        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
