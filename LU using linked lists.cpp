/*
---------------------------------------------------------
TP: LU Decomposition Linked Lists
Student: Rym KHOUMERI
Group: group 5
Date: 28/11/2025

Objective:
    Implement LU decomposition using a
    linked-list based matrix representation.

Description:
    - Matrix A is stored as an array of linked lists (each row is a linked list).
    - LU decomposition is performed in-place.
    - Pivoting swaps both rows of A and corresponding entries in B.
    - Forward and backward substitution compute the solution X.
    - Recursive functions are used to display each row and each elimination step.

---------------------------------------------------------
*/
#include <iostream>
#include <cmath> // Required for fabs(), used in pivot selection and comparisons
using namespace std;

//  Singly Linked List Node
// Represents a single element in a row of the matrix
struct Node {
    double value; // Value of the matrix element
    Node* next;   // Pointer to the next element in the row
    Node(double v = 0.0) : value(v), next(nullptr) {}
};

// Doubly Linked List Node
// Allows backward traversal if needed (not used here, but gives flexibility)
struct DNode {
    double value;
    DNode* next;
    DNode* prev;
    DNode(double v = 0.0) : value(v), next(nullptr), prev(nullptr) {}
};

// Matrix Allocation Functions
// Allocate a n*n matrix using singly linked list rows
Node** allocateMatrix(int n) {
    Node** M = new Node*[n]; // Array of row pointers
    for (int i = 0; i < n; i++) {
        Node* head = nullptr; // Start of current row
        Node* tail = nullptr; // Keep track of last node to append efficiently
        for (int j = 0; j < n; j++) {
            Node* newNode = new Node(); // Create new element
            if (!head) head = newNode;  // First element becomes head
            else tail->next = newNode;  // Link previous element to new one
            tail = newNode;             // Move tail pointer
        }
        M[i] = head; // Store row head in matrix
    }
    return M;
}

// Allocate a n*n matrix using doubly linked list rows
DNode** allocateDMatrix(int n) {
    DNode** M = new DNode*[n]; // Array of row pointers
    for (int i = 0; i < n; i++) {
        DNode* head = nullptr;
        DNode* tail = nullptr;
        for (int j = 0; j < n; j++) {
            DNode* newNode = new DNode();
            if (!head) head = newNode;
            else { tail->next = newNode; newNode->prev = tail; } // Link previous node for doubly linked
            tail = newNode;
        }
        M[i] = head; // Store row head
    }
    return M;
}

//Recursive Print Functions
// Recursively print one row of a singly linked list
void printRow(Node* row){
    if(!row){ cout<<endl; return; }  // End of row
    cout << row->value << "\t";      // Print current value
    printRow(row->next);    // Recursive call to next element
}

// Recursively print entire matrix (singly linked list)
void printMatrix(Node** M,int n,string title){
    cout << "\n--- " << title << " ---\n";
    for(int i=0;i<n;i++) printRow(M[i]);
}

// Recursively print one row of a doubly linked list
void printDRow(DNode* row){
    if(!row){ cout<<endl; return; }
    cout << row->value << "\t";
    printDRow(row->next);
}

// Recursively print entire matrix (doubly linked list)
void printDMatrix(DNode** M,int n,string title){
    cout << "\n--- " << title << " ---\n";
    for(int i=0;i<n;i++) printDRow(M[i]);
}

// Swap Rows
// Swap two rows in the matrix :pointer swap
void swapRows(Node** M,int r1,int r2){ Node* tmp = M[r1]; M[r1] = M[r2]; M[r2] = tmp; }
void swapRows(DNode** M,int r1,int r2){ DNode* tmp = M[r1]; M[r1] = M[r2]; M[r2] = tmp; }

int main(){
    int choice;
    cout << "Choose matrix type (0: singly linked, 1: doubly linked): ";
    cin >> choice; // Allow user to choose type of linked list representation
    //it makes no difference in the solution but its ok

    int n;
    cout << "Enter size n: ";
    cin >> n; // Number of rows/columns in square matrix

    if(choice==0){
        //  Singly linked list
        Node** LU = allocateMatrix(n); // Allocate LU matrix
        double* B = new double[n];      // Right-hand side vector
        double* Y = new double[n];      // Temporary vector for forward substitution
        double* X = new double[n];      // Solution vector

        // Input matrix A
        cout << "\nEnter matrix A:\n";
        for(int i=0;i<n;i++){
            Node* p = LU[i];            // Start of current row
            for(int j=0;j<n;j++){
                cin >> p->value;        // Read value into current node
                p = p->next;            // Move to next column
            }
        }

        // Input vector B
        cout << "Enter vector B:\n";
        for(int i=0;i<n;i++) cin >> B[i];

        // ---------------- LU decomposition with partial pivoting ----------------
        for(int k=0;k<n;k++){
            // --- Partial Pivoting ---
            Node* pk = LU[k];
            Node* pmax = pk;
            double maxVal = fabs(pk->value); // Start with diagonal element
            int pivotRow = k;

            // Find maximum in current column for pivot
            for(int r=k+1;r<n;r++){
                Node* pr = LU[r];
                for(int c=0;c<k;c++) pr = pr->next; // Move to column k
                if(fabs(pr->value) > maxVal){
                    maxVal = fabs(pr->value);
                    pivotRow = r;
                    pmax = pr;
                }
            }

            // Swap rows if necessary
            if(pivotRow != k){
                cout<<"\nPivoting: swap row "<<k<<" with row "<<pivotRow<<endl;
                swapRows(LU,k,pivotRow);
                swap(B[k],B[pivotRow]);
                printMatrix(LU,n,"Matrix after row swap");
            }

            // Pivot element
            Node* pivotNode = LU[k];
            for(int c=0;c<k;c++) pivotNode = pivotNode->next;
            if(fabs(pivotNode->value) < 1e-12){ cout << "Zero pivot!" << endl; return 0; }

            // Elimination
            for(int i=k+1;i<n;i++){
                Node* rowI = LU[i];
                Node* rowK = LU[k];
                for(int c=0;c<k;c++){ rowI=rowI->next; rowK=rowK->next; }

                double factor = rowI->value / rowK->value; // Multiplier for elimination
                rowI->value = factor; // Store L factor in lower part

                Node* pI = rowI->next;
                Node* pK = rowK->next;
                for(int j=k+1;j<n;j++){
                    pI->value = pI->value - factor * pK->value; // Eliminate upper part
                    pI=pI->next;
                    pK=pK->next;
                }
            }

            printMatrix(LU,n,"After eliminating column "+to_string(k)); // Display progress
        }

        //  Forward substitution (Ly = B)
        for(int i=0;i<n;i++){
            double sum=0;
            Node* p = LU[i];
            for(int j=0;j<i;j++){ sum += p->value * Y[j]; p=p->next; }
            Y[i] = B[i]-sum; // Compute Y[i] using previously computed values
        }

        // Backward substitution (Ux = Y)
        for(int i=n-1;i>=0;i--){
            double sum=0;
            Node* p = LU[i];
            for(int j=0;j<i+1;j++) p = p->next; // Move to column i+1
            for(int j=i+1;j<n;j++){ sum += p->value * X[j]; p=p->next; }
            Node* pi = LU[i];
            for(int j=0;j<i;j++) pi=pi->next; // Pivot element
            X[i] = (Y[i]-sum)/pi->value; // Solve for X[i]
        }

        printMatrix(LU,n,"Final LU (Combined)");
        cout<<"\nSolution X:\n";
        for(int i=0;i<n;i++) cout<<X[i]<<" "; cout<<endl;

        //  Free memory
        for(int i=0;i<n;i++){
            Node* p = LU[i];
            while(p){ Node* next=p->next; delete p; p=next; }
        } // free memory
        delete[] LU; delete[] B; delete[] Y; delete[] X;
    }
    else{
        // Doubly linked list
        DNode** LU = allocateDMatrix(n);
        double* B = new double[n];
        double* Y = new double[n];
        double* X = new double[n];

        cout << "\nEnter matrix A:\n";
        for(int i=0;i<n;i++){
            DNode* p = LU[i];
            for(int j=0;j<n;j++){
                cin >> p->value;
                p=p->next;
            }
        }

        cout << "Enter vector B:\n";
        for(int i=0;i<n;i++) cin >> B[i];

        //  LU decomposition with partial pivoting
        for(int k=0;k<n;k++){
            DNode* pk = LU[k];
            DNode* pmax = pk;
            double maxVal = fabs(pk->value);
            int pivotRow = k;

            for(int r=k+1;r<n;r++){
                DNode* pr = LU[r];
                for(int c=0;c<k;c++) pr = pr->next;
                if(fabs(pr->value) > maxVal){
                    maxVal = fabs(pr->value);
                    pivotRow = r;
                    pmax = pr;
                }
            }

            if(pivotRow != k){
                cout<<"\nPivoting: swap row "<<k<<" with row "<<pivotRow<<endl;
                swapRows(LU,k,pivotRow);
                swap(B[k],B[pivotRow]);
                printMatrix(LU,n,"Matrix after row swap");
            }

            DNode* pivotNode = LU[k];
            for(int c=0;c<k;c++) pivotNode = pivotNode->next;
            if(fabs(pivotNode->value) < 1e-12){ cout << "Zero pivot!" << endl; return 0; }

            for(int i=k+1;i<n;i++){
                DNode* rowI = LU[i];
                DNode* rowK = LU[k];
                for(int c=0;c<k;c++){ rowI=rowI->next; rowK=rowK->next; }

                double factor = rowI->value / rowK->value;
                rowI->value = factor;

                DNode* pI = rowI->next;
                DNode* pK = rowK->next;
                for(int j=k+1;j<n;j++){
                    pI->value = pI->value - factor * pK->value;
                    pI=pI->next;
                    pK=pK->next;
                }
            }

            printMatrix(LU,n,"After eliminating column "+to_string(k));
        }

        // Forward substitution
        for(int i=0;i<n;i++){
            double sum=0;
            DNode* p = LU[i];
            for(int j=0;j<i;j++){ sum += p->value * Y[j]; p=p->next; }
            Y[i] = B[i]-sum;
        }

        // Backward substitution
        for(int i=n-1;i>=0;i--){
            double sum=0;
            DNode* p = LU[i];
            for(int j=0;j<i+1;j++) p = p->next;
            for(int j=i+1;j<n;j++){ sum += p->value * X[j]; p=p->next; }
            DNode* pi = LU[i];
            for(int j=0;j<i;j++) pi=pi->next;
            X[i] = (Y[i]-sum)/pi->value;
        }

        printMatrix(LU,n,"Final LU (Combined)");
        cout<<"\nSolution X:\n";
        for(int i=0;i<n;i++) cout<<X[i]<<" "; cout<<endl;

        // Free memory
        for(int i=0;i<n;i++){
            DNode* p = LU[i];
            while(p){ DNode* next=p->next; delete p; p=next; }
        }
        delete[] LU; delete[] B; delete[] Y; delete[] X;
    }

    return 0;
} // u can use the example given in the course to test if this code works well
// the matrix A= 1 4 -3 ; 1 3 -1 ; -2 3 -1
// the vector b= 0 4 1
// expected result: 1 2 3
