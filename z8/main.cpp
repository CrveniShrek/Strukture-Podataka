#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef struct Cvor* poz;
typedef struct Cvor {
    int el;
    poz lijevo;
    poz desno;
} Cvor;

typedef struct Red* red;
typedef struct Red {
    poz el;
    red next;
} Red;

poz umetni(poz root, int x) {

    if (root == NULL) {
        poz novi = (poz)malloc(sizeof(Cvor));

        novi->el = x;
        novi->lijevo = NULL;
        novi->desno = NULL;

        return novi;
    }

    if (x < root->el)
        root->lijevo = umetni(root->lijevo, x);

    else if (x > root->el)
        root->desno = umetni(root->desno, x);

    return root;
}

void inorder(poz root) {

    if (root == NULL)
        return;

    inorder(root->lijevo);
    printf("%d ", root->el);
    inorder(root->desno);
}

void preorder(poz root) {

    if (root == NULL)
        return;

    printf("%d ", root->el);
    preorder(root->lijevo);
    preorder(root->desno);
}

void postorder(poz root) {

    if (root == NULL)
        return;

    postorder(root->lijevo);
    postorder(root->desno);
    printf("%d ", root->el);
}

poz trazi(poz root, int x) {

    if (root == NULL)
        return NULL;

    if (root->el == x)
        return root;

    if (x < root->el)
        return trazi(root->lijevo, x);

    return trazi(root->desno, x);
}

poz najmanji(poz root) {

    while (root->lijevo != NULL)
        root = root->lijevo;

    return root;
}

poz obrisi(poz root, int x) {

    if (root == NULL)
        return NULL;

    if (x < root->el)
        root->lijevo = obrisi(root->lijevo, x);

    else if (x > root->el)
        root->desno = obrisi(root->desno, x);

    else {

        if (root->lijevo == NULL) {
            poz temp = root->desno;
            free(root);
            return temp;
        }

        if (root->desno == NULL) {
            poz temp = root->lijevo;
            free(root);
            return temp;
        }

        poz temp = najmanji(root->desno);

        root->el = temp->el;

        root->desno = obrisi(root->desno, temp->el);
    }

    return root;
}

void level_order(poz root) {

    if (root == NULL)
        return;

    red front = NULL;
    red rear = NULL;

    // UBACIVANJE KORIJENA
    red novi = (red)malloc(sizeof(struct Red));
    novi->el = root;
    novi->next = NULL;

    front = novi;
    rear = novi;

    while (front != NULL) {

        // IZBACIVANJE PRVOG ELEMENTA
        red temp = front;
        poz curr = temp->el;

        front = front->next;

        if (front == NULL)
            rear = NULL;

        free(temp);

        printf("%d ", curr->el);

        // UBACIVANJE LIJEVOG DJETETA
        if (curr->lijevo != NULL) {

            red novi = (red)malloc(sizeof(struct Red));
            novi->el = curr->lijevo;
            novi->next = NULL;

            if (rear == NULL)
                front = novi;
            else
                rear->next = novi;

            rear = novi;
        }

        // UBACIVANJE DESNOG DJETETA
        if (curr->desno != NULL) {

            red novi = (red)malloc(sizeof(struct Red));
            novi->el = curr->desno;
            novi->next = NULL;

            if (rear == NULL)
                front = novi;
            else
                rear->next = novi;

            rear = novi;
        }
    }
}

void oslobodi(poz root) {

    if (root == NULL)
        return;

    oslobodi(root->lijevo);
    oslobodi(root->desno);

    free(root);
}

void main() {

    poz root = NULL;
    int izbor, x;

    do {

        printf("\n\n1 - Umetanje elementa");
        printf("\n2 - Inorder");
        printf("\n3 - Preorder");
        printf("\n4 - Postorder");
        printf("\n5 - Level order");
        printf("\n6 - Brisanje elementa");
        printf("\n7 - Trazenje elementa");
        printf("\n8 - Izlaz");

        printf("\nOdabir: ");
        scanf("%d", &izbor);

        switch (izbor) {

        case 1:
            printf("Unesi element: ");
            scanf("%d", &x);

            if (trazi(root, x) != NULL) {
                printf("Element vec postoji!\n");
            }
            else {
                root = umetni(root, x);
            }
            break;

        case 2:
            printf("Inorder: ");
            inorder(root);
            break;

        case 3:
            printf("Preorder: ");
            preorder(root);
            break;

        case 4:
            printf("Postorder: ");
            postorder(root);
            break;

        case 5:
            printf("Level order: ");
            level_order(root);
            break;

        case 6:
            printf("Element za brisanje: ");
            scanf("%d", &x);

            if (trazi(root, x) == NULL) {
                printf("Element ne postoji!\n");
            }
            else {
                root = obrisi(root, x);
                printf("Element obrisan!\n");
            }
            break;

        case 7:
            printf("Element za trazenje: ");
            scanf("%d", &x);

            if (trazi(root, x) != NULL)
                printf("Element pronaden!\n");
            else
                printf("Element nije pronaden!\n");
            break;

        case 8:
            printf("Izlaz iz programa.\n");
            break;

        }

    } while (izbor != 8);

    oslobodi(root);
}