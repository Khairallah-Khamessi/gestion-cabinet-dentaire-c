#include <stdio.h>
#include <string.h>
 
#define MAX_PATIENTS 100
#define MAX_RDV 200
#define MAX_FACTURES 200
 
 
typedef struct {
    int id;
    char nom[50];
    char prenom[50];
    char dateNaissance[15];
    char telephone[15];
    char adresse[100];
    char groupeSanguin[5];
    char historique[80];
    int actif; /* 1=actif, 0=supprime */
} Patient;
 
typedef struct {
    int id;
    int idPatient;
    char date[15];
    char heure[6];
    char motif[80];
    int statut; /* 0=Planifie, 1=Confirme, 2=Annule, 3=Termine */
} RendezVous;
 
typedef struct {
    int id;
    int idPatient;
    char date[15];
    char soin[80];
    float montant;
    int paye; /* 0=Non paye, 1=Paye */
} Facture;
 
 
Patient patients[MAX_PATIENTS];
RendezVous rdvs[MAX_RDV];
Facture factures[MAX_FACTURES];
 
int nbPatients = 0;
int nbRdvs = 0;
int nbFactures = 0;
 
int id_patient = 1;
int id_rdv = 1;
int id_facture = 1;
 

 
/* Recherche d'un patient par ID */
int trouverPatient(int id) {
    int i;
    for (i = 0; i < nbPatients; i++)
        if (patients[i].id == id && patients[i].actif)
            return i;
    return -1;
}
 
void ajouterPatient() {
    if (nbPatients >= MAX_PATIENTS) {
        printf("Tableau plein !\n");
        return;
    }
 
    Patient p;
    p.id = id_patient++;
    p.actif = 1;
 
    printf("Nom: ");
    scanf(" %[^\n]", p.nom);
 
    printf("Prenom: ");
    scanf(" %[^\n]", p.prenom);
 
    printf("Date de naissance (JJ/MM/AAAA): ");
    scanf("%s", p.dateNaissance);
 
    printf("Telephone: ");
    scanf("%s", p.telephone);
 
    printf("Adresse: ");
    scanf(" %[^\n]", p.adresse);
 
    printf("Groupe sanguin: ");
    scanf("%s", p.groupeSanguin);
 
    printf("Historique medical: ");
    scanf(" %[^\n]", p.historique);
 
    patients[nbPatients++] = p;
    printf("Patient ajoute avec succes ! (ID: %d)\n", p.id);
}
 
void listerPatients() {
    int i, trouve = 0;
    printf("\n%-5s | %-15s | %-15s | %-12s | %-10s\n",
           "ID", "Nom", "Prenom", "Telephone", "Groupe");
    printf("------------------------------------------------------------------\n");
    for (i = 0; i < nbPatients; i++) {
        if (patients[i].actif == 1) {
            printf("%-5d | %-15s | %-15s | %-12s | %-10s\n",
                   patients[i].id,
                   patients[i].nom,
                   patients[i].prenom,
                   patients[i].telephone,
                   patients[i].groupeSanguin);
            trouve = 1;
        }
    }
    if (!trouve) printf("Aucun patient enregistre.\n");
}
 
void rechercherPatient() {
    char motcle[50];
    int i, trouve = 0;
    printf("Nom ou prenom a rechercher: ");
    scanf(" %[^\n]", motcle);
 
    for (i = 0; i < nbPatients; i++) {
        if (patients[i].actif &&
           (strstr(patients[i].nom, motcle) || strstr(patients[i].prenom, motcle))) {
            printf("ID:%d | %s %s | Tel:%s\n",
                   patients[i].id,
                   patients[i].prenom,
                   patients[i].nom,
                   patients[i].telephone);
            trouve = 1;
        }
    }
    if (!trouve) printf("Aucun patient trouve.\n");
}
 
void afficherFichePatient() {
    int id, i;
    printf("ID patient: ");
    scanf("%d", &id);
 
    int pos = trouverPatient(id);
    if (pos == -1) {
        printf("Patient introuvable.\n");
        return;
    }
 
    printf("\n===== FICHE PATIENT =====\n");
    printf("ID            : %d\n", patients[pos].id);
    printf("Nom           : %s\n", patients[pos].nom);
    printf("Prenom        : %s\n", patients[pos].prenom);
    printf("Date naiss.   : %s\n", patients[pos].dateNaissance);
    printf("Telephone     : %s\n", patients[pos].telephone);
    printf("Adresse       : %s\n", patients[pos].adresse);
    printf("Groupe sanguin: %s\n", patients[pos].groupeSanguin);
    printf("Historique    : %s\n", patients[pos].historique);
 
    printf("\n--- Rendez-vous du patient ---\n");
    int rdvTrouve = 0;
    char *statutLabels[] = {"Planifie", "Confirme", "Annule", "Termine"};
    for (i = 0; i < nbRdvs; i++) {
        if (rdvs[i].idPatient == id) {
            printf("  RDV ID:%d | %s %s | Motif: %s | Statut: %s\n",
                   rdvs[i].id, rdvs[i].date, rdvs[i].heure,
                   rdvs[i].motif, statutLabels[rdvs[i].statut]);
            rdvTrouve = 1;
        }
    }
    if (!rdvTrouve) printf("  Aucun rendez-vous.\n");
}
 
void modifierPatient() {
    int id;
    printf("ID patient a modifier: ");
    scanf("%d", &id);
 
    int pos = trouverPatient(id);
    if (pos == -1) {
        printf("Patient introuvable.\n");
        return;
    }
 
    printf("Nouveau telephone (actuel: %s): ", patients[pos].telephone);
    scanf("%s", patients[pos].telephone);
 
    printf("Nouvelle adresse (actuelle: %s): ", patients[pos].adresse);
    scanf(" %[^\n]", patients[pos].adresse);
 
    printf("Nouvel historique (actuel: %s): ", patients[pos].historique);
    scanf(" %[^\n]", patients[pos].historique);
 
    printf("Patient modifie avec succes.\n");
}
 
void supprimerPatient() {
    int id;
    printf("ID patient a supprimer: ");
    scanf("%d", &id);
 
    int pos = trouverPatient(id);
    if (pos == -1) {
        printf("Patient introuvable.\n");
        return;
    }
 
    patients[pos].actif = 0; /* Suppression logique */
    printf("Patient supprime.\n");
}
 
void menuPatients() {
    int choix;
    do {
        printf("\n--- MODULE PATIENTS ---\n");
        printf("1. Ajouter un patient\n");
        printf("2. Lister les patients\n");
        printf("3. Rechercher un patient\n");
        printf("4. Afficher fiche patient\n");
        printf("5. Modifier un patient\n");
        printf("6. Supprimer un patient\n");
        printf("0. Retour\n");
        printf("Choix: ");
        scanf("%d", &choix);
 
        switch (choix) {
            case 1: ajouterPatient(); break;
            case 2: listerPatients(); break;
            case 3: rechercherPatient(); break;
            case 4: afficherFichePatient(); break;
            case 5: modifierPatient(); break;
            case 6: supprimerPatient(); break;
        }
    } while (choix != 0);
}
 
void ajouterRdv() {
    if (nbRdvs >= MAX_RDV) {
        printf("Tableau plein !\n");
        return;
    }
 
    int idP;
    printf("ID patient: ");
    scanf("%d", &idP);
 
    int pos = trouverPatient(idP);
    if (pos == -1) {
        printf("Patient inexistant.\n");
        return;
    }
 
    RendezVous r;
    r.id = id_rdv++;
    r.idPatient = idP;
    r.statut = 0; /* Planifie par defaut */
 
    printf("Date (JJ/MM/AAAA): ");
    scanf("%s", r.date);
 
    printf("Heure (HH:MM): ");
    scanf("%s", r.heure);
 
    printf("Motif: ");
    scanf(" %[^\n]", r.motif);
 
    rdvs[nbRdvs++] = r;
    printf("RDV ajoute ! (ID: %d)\n", r.id);
}
 
void listerRdvs() {
    int i;
    char *statutLabels[] = {"Planifie", "Confirme", "Annule", "Termine"};
 
    printf("\n%-5s | %-10s | %-6s | %-20s | %-15s | %-10s\n",
           "ID", "Date", "Heure", "Motif", "Patient", "Statut");
    printf("------------------------------------------------------------------------\n");
 
    for (i = 0; i < nbRdvs; i++) {
        int pos = trouverPatient(rdvs[i].idPatient);
        char nomPatient[50] = "Inconnu";
        if (pos != -1)
            snprintf(nomPatient, sizeof(nomPatient), "%s %s",
                     patients[pos].prenom, patients[pos].nom);
 
        printf("%-5d | %-10s | %-6s | %-20s | %-15s | %-10s\n",
               rdvs[i].id, rdvs[i].date, rdvs[i].heure,
               rdvs[i].motif, nomPatient, statutLabels[rdvs[i].statut]);
    }
    if (nbRdvs == 0) printf("Aucun rendez-vous.\n");
}
 
void changerStatutRdv() {
    int id, i;
    printf("ID du rendez-vous: ");
    scanf("%d", &id);
 
    for (i = 0; i < nbRdvs; i++) {
        if (rdvs[i].id == id) {
            printf("Statut actuel: %d (0=Planifie, 1=Confirme, 2=Annule, 3=Termine)\n",
                   rdvs[i].statut);
            printf("Nouveau statut: ");
            scanf("%d", &rdvs[i].statut);
            printf("Statut mis a jour.\n");
            return;
        }
    }
    printf("RDV introuvable.\n");
}
 
void menuRdv() {
    int choix;
    do {
        printf("\n--- MODULE RENDEZ-VOUS ---\n");
        printf("1. Ajouter un RDV\n");
        printf("2. Lister les RDV\n");
        printf("3. Changer statut d'un RDV\n");
        printf("0. Retour\n");
        printf("Choix: ");
        scanf("%d", &choix);
 
        switch (choix) {
            case 1: ajouterRdv(); break;
            case 2: listerRdvs(); break;
            case 3: changerStatutRdv(); break;
        }
    } while (choix != 0);
}
 
/* ============================================================
   MODULE FACTURATION (depuis le PDF)
   ============================================================ */
 
void ajouterFacture() {
    if (nbFactures >= MAX_FACTURES) {
        printf("Tableau plein !\n");
        return;
    }
 
    int idP;
    printf("ID patient: ");
    scanf("%d", &idP);
 
    int pos = trouverPatient(idP);
    if (pos == -1) {
        printf("Patient inexistant.\n");
        return;
    }
 
    Facture f;
    f.id = id_facture++;
    f.idPatient = idP;
    f.paye = 0;
 
    printf("Date (JJ/MM/AAAA): ");
    scanf("%s", f.date);
 
    printf("Soin effectue: ");
    scanf(" %[^\n]", f.soin);
 
    printf("Montant (DT): ");
    scanf("%f", &f.montant);
 
    factures[nbFactures++] = f;
    printf("Facture creee ! (ID: %d)\n", f.id);
}
 
void listerFactures() {
    int i;
    float totalF = 0, payeF = 0;
 
    printf("\n%-5s | %-10s | %-10s | %-20s | %-8s | %-6s\n",
           "ID", "Date", "Patient", "Soin", "Montant", "Paye");
    printf("--------------------------------------------------------------------\n");
 
    for (i = 0; i < nbFactures; i++) {
        totalF += factures[i].montant;
        if (factures[i].paye) payeF += factures[i].montant;
 
        printf("%-5d | %-10s | %-10d | %-20s | %-8.2f | %-6s\n",
               factures[i].id, factures[i].date, factures[i].idPatient,
               factures[i].soin, factures[i].montant,
               factures[i].paye ? "Oui" : "Non");
    }
 
    if (nbFactures == 0) {
        printf("Aucune facture.\n");
        return;
    }
 
    printf("--------------------------------------------------------------------\n");
    printf("CA Total   : %.2f DT\n", totalF);
    printf("CA Paye    : %.2f DT\n", payeF);
    printf("Restant    : %.2f DT\n", totalF - payeF);
}
 
void marquerPaye() {
    int id, i;
    printf("ID facture: ");
    scanf("%d", &id);
 
    for (i = 0; i < nbFactures; i++) {
        if (factures[i].id == id) {
            if (factures[i].paye) {
                printf("Facture deja payee.\n");
                return;
            }
            factures[i].paye = 1;
            printf("Paiement enregistre.\n");
            return;
        }
    }
    printf("Facture introuvable.\n");
}
 
void menuFacturation() {
    int choix;
    do {
        printf("\n--- MODULE FACTURATION ---\n");
        printf("1. Creer une facture\n");
        printf("2. Lister les factures\n");
        printf("3. Marquer comme paye\n");
        printf("0. Retour\n");
        printf("Choix: ");
        scanf("%d", &choix);
 
        switch (choix) {
            case 1: ajouterFacture(); break;
            case 2: listerFactures(); break;
            case 3: marquerPaye(); break;
        }
    } while (choix != 0);
}
 

 
void afficherStatistiques() {
    int i;
 
    /* Patients actifs */
    int actifs = 0;
    for (i = 0; i < nbPatients; i++)
        if (patients[i].actif) actifs++;
 
    /* RDV par statut */
    int rdvStatut[4] = {0, 0, 0, 0};
    for (i = 0; i < nbRdvs; i++)
        rdvStatut[rdvs[i].statut]++;
 
    /* Statistiques financieres */
    float totalF = 0, payeF = 0;
    for (i = 0; i < nbFactures; i++) {
        totalF += factures[i].montant;
        if (factures[i].paye) payeF += factures[i].montant;
    }
 
    printf("\n===== STATISTIQUES DU CABINET =====\n");
    printf("Patients actifs  : %d\n", actifs);
    printf("\nRendez-vous :\n");
    printf("  Planifies  : %d\n", rdvStatut[0]);
    printf("  Confirmes  : %d\n", rdvStatut[1]);
    printf("  Annules    : %d\n", rdvStatut[2]);
    printf("  Termines   : %d\n", rdvStatut[3]);
    printf("\nFinances :\n");
    printf("  CA Total   : %.2f DT\n", totalF);
    printf("  CA Paye    : %.2f DT\n", payeF);
    printf("  Restant    : %.2f DT\n", totalF - payeF);
}
 
/* ============================================================
   MENU PRINCIPAL
   ============================================================ */
 
int main() {
    int choix;
 
    printf("============================================================\n");
    printf("        GESTION DU CABINET DENTAIRE\n");
    printf("============================================================\n");
 
    do {
        printf("\n 1. Module Patients\n");
        printf(" 2. Module Rendez-vous\n");
        printf(" 3. Module Facturation\n");
        printf(" 4. Statistiques\n");
        printf(" 0. Quitter\n");
        printf(" Votre choix: ");
        scanf("%d", &choix);
 
        switch (choix) {
            case 1: menuPatients(); break;
            case 2: menuRdv(); break;
            case 3: menuFacturation(); break;
            case 4: afficherStatistiques(); break;
            case 0: printf("Au revoir !\n"); break;
            default: printf("Choix invalide.\n");
        }
 
    } while (choix != 0);
 
    return 0;
}
