#include <stdio.h>
#include <string.h>

int idAvion = 1;
int idAeroport = 1;

typedef struct
{
    int jour;
    int mois;
    int annee;
} Date;

typedef struct
{
    int id;
    char model[100];
    int capacite;
    int statut;
    Date dateEntree;
} Avion;

typedef struct
{
    int id;
    char nom[100];
    Avion flotte[100];
    int nbAvion;
} Aeroport;

Aeroport ajouterAeroport();
Avion ajouterAvion(Aeroport P);
Aeroport ajouterAvion_Aeroport(Aeroport P);
void afficherListeAvions(Aeroport P);
Avion rechercherAvion(Aeroport P, int id);
Aeroport modifierAvion(Aeroport P);
Aeroport supprimerAvion(Aeroport P, int id);
void triAeroport(Aeroport P, int nbAvion);
void coefficientOccupation(Aeroport P);
void statistiques(Aeroport P);


int main()
{
    Aeroport P;
    // Avion tabAvion[100];
    int choix, choix_tri;
    int id;
    P.nbAvion = 0;
    do
    {
        printf("========Menu========\n");
        printf("1 - Ajouter Aeroport \n");
        printf("2 - Ajouter Avion \n");
        printf("3 - Afficher la liste des avions \n");
        printf("4 - Rechercher un avion\n");
        printf("5 - Trier les avions\n");
        printf("6 - Modifier un avion\n");
        printf("7 - Supprimer un avion\n");
        printf("8 - Calcul de coefficient d'occupation\n");
        printf("9 - Statistiques\n");
        printf("10 - Quitter\n");
        printf("votre choix : ");
        scanf("%d", &choix);

        switch (choix)
        {
        case 1:
            P = ajouterAeroport();
            break;
        case 2:
            P = ajouterAvion_Aeroport(P);
            break;
        case 3:
            afficherListeAvions(P);
            break;
        case 4:
            printf("Entrer l'id de l'avion a rechercher : ");
            scanf("%d", &id);
            Avion A = rechercherAvion(P, id);
            if (A.id != -1)
            {
                printf("ID: %d | Modele : %s | Capacite : %d | Statut : %d | Date d'entree : %d/%d/%d\n",
                       A.id,
                       A.model,
                       A.capacite,
                       A.statut,
                       A.dateEntree.jour,
                       A.dateEntree.mois,
                       A.dateEntree.annee);
            }
            else
            {
                printf("Avion introuvable.\n");
            }

            break;
        case 5:
            
            triAeroport(P, P.nbAvion);

            break;
        case 6:
            P= modifierAvion(P);
            break;
        case 7:
            printf("Entrer l'id de l'avion a supprimer : ");
            scanf("%d", &id);
            P = supprimerAvion(P, id);

            break;
        case 8:
            coefficientOccupation(P);
            break;
        case 9:
            statistiques(P);
            break;
        case 10:
            printf("Au revoir!\n");
            break;
        default:
            printf("Choix invalide. Veuillez reessayer.\n");
            break;
        }

    } while (choix != 10);

    return 0;
}

Aeroport ajouterAeroport()
{
    Aeroport P;
    printf("Entrer le nom d'aeroport: ");
    scanf("%s", P.nom);
    P.id = idAeroport++;
    P.nbAvion = 0;
    printf("Aeroport a ete ajouter avec succes !\n");
    return P;
}

Avion ajouterAvion(Aeroport P)
{
    Avion A;
    A.id = idAvion++;
    printf("Entrer le model de l'avion: ");
    scanf("%s", A.model);
    printf("Entrer la capacite de l'avion: ");
    scanf("%d", &A.capacite);
    printf("Quel est le statut de l'avion ? (1.Disponible, 2.En maintenance, 3.En vol): ");
    scanf("%d", &A.statut);
    printf("La date d'entree (jour mois annee) :");
    scanf("%d %d %d", &A.dateEntree.jour, &A.dateEntree.mois, &A.dateEntree.annee);
    printf("Avion ajoute avec succes !\n");
    return A;
}

Aeroport ajouterAvion_Aeroport(Aeroport P)
{

    P.flotte[P.nbAvion] = ajouterAvion(P);
    P.nbAvion++;

    return P;
}

void afficherListeAvions(Aeroport P)
{
    printf("=============================================\n");
    printf("Aeroport : %s (d'id : %d)\n", P.nom, P.id);
    printf("------------- Liste des Avions -------------\n");

    if (P.nbAvion == 0)
    {
        printf("Aucun avion dans cet aeroport.\n");
        return;
    }
    for (int i = 0; i < P.nbAvion; i++)
    {
        printf("ID: %d | Modele : %s | Capacite : %d | Statut : ",
               P.flotte[i].id,
               P.flotte[i].model,
               P.flotte[i].capacite);

        switch (P.flotte[i].statut)
        {
        case 1:
            printf("Disponible");
            break;
        case 2:
            printf("En maintenance");
            break;
        case 3:
            printf("En vol");
            break;
        default:
            printf("choix invalide");
            break;
        }

        printf(" | Date d'entree : %d/%d/%d\n", P.flotte[i].dateEntree.jour, P.flotte[i].dateEntree.mois, P.flotte[i].dateEntree.annee);

        printf("=============================================\n");
    }
}

Avion rechercherAvion(Aeroport P, int id)
{
    for (int i = 0; i < P.nbAvion; i++)
    {
        if (P.flotte[i].id == id)
        {
            return P.flotte[i];
        }
    }
    Avion A;
    A.id = -1;
    return A;
}


Aeroport modifierAvion(Aeroport P) {
    if(P.nbAvion == 0){
        printf("Aucun avion trouve :");
        return P;
    }

    int idAvion, i;
    int trouve = 0;
    int choix;
    printf("Entrer l'id de l'avion a modifier: ");
    scanf("%d",&idAvion);

    for(i=0; i < P.nbAvion; i++){
        if(P.flotte[i].id==idAvion){
            trouve = 1;
            do{
                printf("Que voulez-vous modifier ?\n");
                printf("1. Model\n");
                printf("2. Capacite\n");
                printf("3. Statut\n");
                printf("4. Quitter\n");
                printf("Votre choix : ");
                scanf("%d", &choix);

            switch(choix){
                case 1: printf("Modifier le model de l'avion: ");
                        scanf("%s",P.flotte[i].model);
                        break;
                case 2: printf("Modifier la capacite de l'avion: ");
                        scanf("%d", &P.flotte[i].capacite);
                        break;
                case 3:printf("Modifier le statut de l'avion ? (1.Disponible, 2.En maintenance, 3.En vol): ");
                        scanf("%d", &P.flotte[i].statut);
                        break;
                case 4: printf("Quitter.\n");
                           break;
                default :printf("Choix invalide.\n");
                           break;
            }

            }while(choix!=4);
        }
    }
    if(trouve==0){
        printf("Avion introuvable.\n");
    }
    return P;
}


Aeroport supprimerAvion(Aeroport P, int id)
{
    int index = -1;

    for (int i = 0; i < P.nbAvion; i++)
    {
        if (P.flotte[i].id == id)
        {
            index = i;
            break;
        }
    }

    if (index == -1)
    {
        printf("Avion avec ID %d introuvable.\n", id);
        return P;
    }

    for (int i = index; i < P.nbAvion - 1; i++)
    {
        P.flotte[i] = P.flotte[i + 1];
    }

    P.nbAvion--;

    printf(" Avion avec ID %d supprimé avec succès.\n", id);
    return P;
}

void triAeroport(Aeroport P, int nbAvion)
{
    int choix_tri;
    printf("Veuillez entrer la methode de tri: \n");
    printf("1. Tri par modele alphabetique\n");
    printf("2. Tri par capacite\n");
    printf("Votre choix: ");
    scanf("%d", &choix_tri);

    switch (choix_tri)
    {
    case 1: 
    {
        Avion Atemp;
        for (int i = 0; i < nbAvion - 1; i++)  
        {
            for (int j = 0; j < nbAvion - 1 - i; j++)  
            {
                if (strcmp(P.flotte[j].model, P.flotte[j + 1].model) > 0)  
                {
                   
                    Atemp = P.flotte[j];
                    P.flotte[j] = P.flotte[j + 1];
                    P.flotte[j + 1] = Atemp;
                }
            }
        }

        
        printf("Avions tries par modele alphabetique:\n");
        for (int i = 0; i < nbAvion; i++)
        {
            printf("ID: %d | Modele : %s | Capacite : %d | Statut : %d | Date d'entree : %d/%d/%d\n",
                   P.flotte[i].id,
                   P.flotte[i].model,
                   P.flotte[i].capacite,
                   P.flotte[i].statut,
                   P.flotte[i].dateEntree.jour,
                   P.flotte[i].dateEntree.mois,
                   P.flotte[i].dateEntree.annee);
        }
    }
    break;

    case 2: 
    {
        Avion Atemp;
        for (int i = 0; i < nbAvion - 1; i++)  
        {
            for (int j = 0; j < nbAvion - 1 - i; j++)  
            {
                if (P.flotte[j].capacite > P.flotte[j + 1].capacite)  
                {
                    Atemp = P.flotte[j];
                    P.flotte[j] = P.flotte[j + 1];
                    P.flotte[j + 1] = Atemp;
                }
            }
        }

        
        printf("Avions tries par capacite:\n");
        for (int i = 0; i < nbAvion; i++)
        {
            printf("ID: %d | Modele : %s | Capacite : %d | Statut : %d | Date d'entree : %d/%d/%d\n",
                   P.flotte[i].id,
                   P.flotte[i].model,
                   P.flotte[i].capacite,
                   P.flotte[i].statut,
                   P.flotte[i].dateEntree.jour,
                   P.flotte[i].dateEntree.mois,
                   P.flotte[i].dateEntree.annee);
        }
    }
    break;

    default:
        printf("Methode de tri invalide.\n");
        break;
    }
}



void coefficientOccupation(Aeroport P){
    if (P.nbAvion == 0)
    {
        printf("\n Aucun Avion dans l'airoport. \n");
        return;
    }

    int temp = 0;
    for (int i = 0; i < P.nbAvion; i++)
    {
        if (P.flotte[i].statut == 1)
        {
            temp++;
        }
    }
    float coeff = ((float)temp / P.nbAvion) * 100;

    printf("Le coefficient d'occupation d'aeroport est : %.2f\n", coeff);
}


void statistiques(Aeroport P) {
    if (P.nbAvion == 0) {
        printf("Aucun Avion dans l'aéroport.\n");
        return;
    }

    int disponible = 0, en_maintenance = 0, en_Vol = 0, capaciteTotal = 0;
    int maxCap = P.flotte[0].capacite; 
    int minCap = P.flotte[0].capacite; 

    // Calcul des statistiques
    for (int i = 0; i < P.nbAvion; i++) {
        capaciteTotal = capaciteTotal + P.flotte[i].capacite;

        
        if (P.flotte[i].statut == 1)
            disponible++;
        else if (P.flotte[i].statut == 2)
            en_maintenance++;
        else if (P.flotte[i].statut == 3)
            en_Vol++;

        
        if (P.flotte[i].capacite > maxCap)
            maxCap = P.flotte[i].capacite;
        if (P.flotte[i].capacite < minCap)
            minCap = P.flotte[i].capacite;
    }

    
    printf("\nStatistiques de %s  \n", P.nom);
    printf("Nombre total d'avions: %d\n", P.nbAvion);
    printf("Disponible: %d | En maintenance: %d | En vol: %d\n", disponible, en_maintenance, en_Vol);
    printf("Capacite totale: %d\n", capaciteTotal);
    printf("Plus grande capacite: %d | Plus petite capacite: %d\n", maxCap, minCap);
}
