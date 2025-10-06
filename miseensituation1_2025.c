#include<stdio.h>
#include<string.h>

typedef struct {
    char nom[50];
    float prix;
    int quantite;
    int categorie;
} Produit;
void ajouterProduit(Produit inventaire[], int *nb_produits);
void afficherInventaire(Produit inventaire[], int nb_produits);
int rechercherProduit(const Produit inventaire[], int nb_produits, const char *nom_recherche);
void mettreAJourStock(Produit inventaire[], int nb_produits);
float calculerValeurTotale(const Produit inventaire[], int nb_produits);
void supprimerProduit(Produit inventaire[], int *nb_produits);


int main (){
    int choix;
    Produit inventaire[50];
    int nb_produits = 0;
    char nom_recherche[10];

    do {
        printf("\n\t Menu: \t\n");
        printf("1. Ajouter produit\n");
        printf("2. Afficher inventaire\n");
        printf("3. Rechercher produit\n");
        printf("4. Mettre à jour stock\n");
        printf("5. Calculer valeur totale\n");
        printf("6. Supprimer produit\n");
        printf("7. Quitter\n");
        printf("Votre choix: ");
        scanf("%d", &choix);

        switch (choix) {
            case 1:
                ajouterProduit(inventaire, &nb_produits);
                break;
            case 2:
                afficherInventaire(inventaire, nb_produits);
                break;
            case 3:
                printf("Entrez le nom du produit à rechercher: ");
                scanf("%s", nom_recherche);
                int temp = rechercherProduit(inventaire, nb_produits, nom_recherche);
                if (temp != -1) {
                    printf("Produit trouvé à la position %d:\n", temp + 1);
                    printf("  Nom: %s\n", inventaire[temp].nom);
                    printf("  Prix: %.2f$\n", inventaire[temp].prix);
                    printf("  Quantité: %d\n", inventaire[temp].quantite);
                    printf("  Catégorie: %d\n", inventaire[temp].categorie);
                } else {
                    printf("Produit introuvable.\n");
                }
                break;
            case 4:
                mettreAJourStock(inventaire, nb_produits);
                break;
            case 5:
                float total = calculerValeurTotale(inventaire, nb_produits);
                printf("La valeur totale du stock est : %.2f$\n", total);
                break;
            case 6:
                supprimerProduit(inventaire, &nb_produits);
                break;
            case 7:
                printf("Quitter!\n");
                break;
            default:
                printf("Choix invalide, veuillez réessayer.\n");
                break;
        }

    } while (choix != 7);

    return 0;
}

void ajouterProduit(Produit inventaire[], int *nb_produits) {
    if (*nb_produits >= 50) {
        printf("Impossible d'ajouter plus de produits.\n");
    }

    Produit p;

    printf("Entrez le nom du produit: ");
    scanf("%s", p.nom); 

    printf("Entrez le prix: ");
    scanf("%f", &p.prix);

    printf("Entrez la quantité: ");
    scanf("%d", &p.quantite);

    printf("Entrez la catégorie: 1 pour smartphone, 2 pour ordinateur, 3 pour accessoire ");
    scanf("%d", &p.categorie);

    while (p.prix <= 0 || p.quantite < 0 || (p.categorie != 1 && p.categorie != 2 && p.categorie != 3)){
        printf("Veuillez vérifier les donnés\n");
        printf("Entrez le nom du produit: ");
        scanf("%s", p.nom); 

        printf("Entrez le prix: ");
        scanf("%f", &p.prix);

        printf("Entrez la quantité: ");
        scanf("%d", &p.quantite);

        printf("Entrez la catégorie: 1 pour smartphone, 2 pour ordinateur, 3 pour accessoire: ");
        scanf("%d", &p.categorie);
    }


    inventaire[*nb_produits] = p;
    (*nb_produits)++;

    printf("Produit ajouté avec succès.\n");
}
   


void afficherInventaire(Produit inventaire[], int nb_produits) {
    if (nb_produits == 0) {
        printf("L'inventaire est vide.\n");
    }

    for (int i = 0; i < nb_produits; i++) {
        printf("Produit %d:\n", i + 1);
        printf("  Nom: %s\n", inventaire[i].nom);
        printf("  Prix: %.2f$\n", inventaire[i].prix);
        printf("  Quantité: %d\n", inventaire[i].quantite);
        printf("  Catégorie: %d\n", inventaire[i].categorie);
        
    }
}

int rechercherProduit(const Produit inventaire[], int nb_produits, const char *nom_recherche){
    for (int i = 0; i < nb_produits; i++) {
        if(strcmp(inventaire[i].nom, nom_recherche) == 0){
            return i;
        }
    }
    return -1;
}

void mettreAJourStock(Produit inventaire[], int nb_produits){
    char nom_update[50]; 
    printf("Entrez le nom du produit à mettre à jour : ");
    scanf("%s", nom_update);

    int index = rechercherProduit(inventaire, nb_produits, nom_update);
    if (index != -1) {
        int nouvelle_quantite;
        printf("Entrez la nouvelle quantité: ");
        scanf("%d", &nouvelle_quantite);
        if (nouvelle_quantite >= 0) {
            inventaire[index].quantite = nouvelle_quantite;
            printf("Quantité mise à jour avec succès.\n");
        } else {
            printf("La quantité ne peut pas être négative.\n");
        }
    } else {
        printf("Produit introuvable.\n");
    }
}


float calculerValeurTotale(const Produit inventaire[], int nb_produits) {
    float total = 0;
    for (int i = 0; i < nb_produits; i++) {
        total += inventaire[i].prix * inventaire[i].quantite;
    }
    return total;
}


void supprimerProduit(Produit inventaire[], int *nb_produits){
    char nom_supprimer[10];
    printf("Entrez le nom du produit à supprimer: ");
    scanf("%s", nom_supprimer);
    int index = rechercherProduit(inventaire, *nb_produits, nom_supprimer);
    if (index != -1) {

       for (int i = index; i < *nb_produits - 1; i++) {
            inventaire[i] = inventaire[i + 1];
        }
        (*nb_produits)--;
        printf("Produit supprimé avec succès.\n");
    } else {
        printf("Produit introuvable.\n");
    }
}