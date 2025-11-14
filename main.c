#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
typedef struct Livre {
    char titre[100];
    char auteur[100];
    char editeur[100];
    int anne_publication;
    char categorie[20];
    char langue[20];
    float prix;
    int quantite;
} livre;


int motDePasse() {
    char motDePasseUtilisateur[15];
    int tentativesRestantes = 3;
    int authentificationReussie = 0;

    for (int i = 0; i < 3; i++) {
        printf("\nEntrez le mot de passe : \t");

        int positionCaractere = 0;
        char caractereSaisi;

        while ((caractereSaisi = getch()) != '\r' && caractereSaisi != '\n') {
            if (caractereSaisi == '\b' && positionCaractere > 0) {
                printf("\b \b");
                positionCaractere--;
            } else {
                motDePasseUtilisateur[positionCaractere++] = caractereSaisi;
                printf("*");
            }
        }

        motDePasseUtilisateur[positionCaractere] = '\0';

        if ((strcmp(motDePasseUtilisateur, "ensah") != 0) && (strcmp(motDePasseUtilisateur, "ENSAH") != 0)) {
            if (i != 2)
                printf("\nErreur\nEntrez le mot de passe (il reste encore %d tentative)\t:\n", tentativesRestantes - i);
            else
                printf("Desole, vous ne pouvez pas acceder à la Bibliotheque!\n");
        } else {
            authentificationReussie = 1;
            break;
        }
    }

    return authentificationReussie;
}





void affiche() {
    system("cls");
    system("color 60");
    char c[100];
    FILE *fp = fopen("fp.txt", "rt");
    rewind(fp);
    printf("Liste des livres dans la bibliothèque :\n");
//   printf("%-30s %-20s %-20s %-20s %-15s %-25s %-10s %-10s\n","Titre", "Auteur", "Editeur", "Categorie", "Langue", "Annee_de_publication", "Prix", "Quantite");
   printf("Titre        Auteur          Editeur        Categorie        Langue        Annee_publication      Prix     Quantite\n");



    if (fp == NULL) {
        printf("Erreur lors de l'ouverture du fichier");
        return;
    }

    while (fgets(c, 100, fp) != NULL) {
        printf("%s", c);
    }
    getch();
    fclose(fp);

}

void recherche (livre l){
    livre a;
    char c;
    int t=0;
    FILE* fp=fopen("fp.txt" , "rt+");
    if (fp==NULL) {
        printf("Erreur d'ouverture du fichier.\n");
        exit(1);
    }
   printf("Entrez le titre du livre a rechercher :  \n");printf("Remarque : appuyer sur l'option '_' s'il ya d'espace : "); scanf("%s",a.titre);
   while(fscanf(fp, "%s\t\t%s\t\t%s\t\t%s\t\t%s\t\t%d\t\t%f\t\t%d",l.titre,l.auteur,l.editeur,l.categorie,l.langue,&l.anne_publication,&l.prix,&l.quantite) == 8){
   if(strcmp(l.titre,a.titre)==0){
    printf("Livre '%s' trouve dans la bibliotheque.\n", a.titre);
    t=1;
    printf("Veuillez les informations de ce livre? [Y/N] : ");
    scanf(" %c", &c);

    if((c == 'Y') || (c == 'y')){
  printf("le titre :%s\n",l.titre);
  printf("l'auteur :%s\n",l.auteur);
  printf("l'editeur :%s\n",l.editeur);
  printf("la categorie :%s\n",l.categorie);
  printf("la langue :%s\n",l.langue);
  printf("l'anne de publication :%d\n",l.anne_publication);
  printf("le prix :%.2f\n",l.prix);
  printf("la quantite :%d\n",l.quantite);
  printf("Veuillez ressayer une fois de plus? [Y/N] : ");
        scanf(" %c", &c);

         if((c == 'Y') || (c == 'y'))
           recherche(l);
         else
        printf("Retour au menu\n");
  }
    else
    printf("Retour au menu\n");
    break;
}
   }
   if(t==0){
    printf("Livre '%s' non trouve dans la bibliotheque.\n", a.titre);
    printf("Veuillez ressayer une fois de plus? [Y/N] : ");
        scanf(" %c", &c);

         if((c == 'Y') || (c == 'y'))
           recherche(l);
         else
        printf("Retour au menu\n");
     }
    getch();
    fclose(fp);
}

int rechercheParTitre( char *titre) {
    livre l;
    int found = 0;
   FILE *fp=fopen("fp.txt","rt");
    if (fp == NULL) {
        printf("Erreur lors de l''ouverture du fichier.\n");
        exit(1);
    }
    rewind(fp);

    while (fscanf(fp, "%s\t\t%s\t\t%s\t\t%s\t\t%s\t\t%d\t\t%f\t\t%d",l.titre, l.auteur, l.editeur, l.categorie, l.langue, &l.anne_publication, &l.prix, &l.quantite) == 8) {
        if (strcmp(l.titre, titre) == 0) {
            printf("Livre '%s' trouve dans la bibliotheque.\n", titre);
            found = 1;
            break;
        }
         }

    if (!found) {
        printf("Livre '%s' non trouve dans la bibliotheque.\n", titre);
    }
    fclose (fp);
    return found;
}

void emprunter() {
    char titre[100];
     char nomEtudiant[100], id[100];

    printf("Entrez le titre du livre a emprunter : ");
    scanf("%99s", titre);

    int resultatRecherche = rechercheParTitre(titre);

    if (resultatRecherche == 1) {
        int quantiteDispo = quantiteDisponible(titre);

        if (quantiteDispo > 0) {
                printf("Entrez votre nom : ");
            scanf("%99s", nomEtudiant);

            printf("Entrez votre ID : ");
            scanf("%99s", id);
            printf("Felicitations %s, vous avez emprunte le livre : %s\n", nomEtudiant, titre);
            miseAJourQuantite(titre, quantiteDispo - 1);
            ajouterHistorique(titre, 1, nomEtudiant, id);
        } else {
            printf("Desole, le livre '%s' n'est pas disponible pour l'emprunt.\n", titre);
        }
    } else if (resultatRecherche == 0) {
        printf("Ce livre n'existe pas dans la bibliotheque.\n");
    }

    getch();
}
void miseAJourQuantite(char *titre, int nouvelleQuantite) {
    FILE *fp = fopen("fp.txt", "rt");
    if (fp == NULL) {
        printf("Erreur lors de l'ouverture du fichier.\n");
        exit(1);
    }

    FILE *temp = fopen("temp.txt", "wt");
    if (temp == NULL) {
        printf("Erreur lors de la creation du fichier temporaire.\n");
        fclose(fp);
        exit(1);
    }

    livre l;
    rewind(fp);

    while (fscanf(fp, "%s\t\t%s\t\t%s\t\t%s\t\t%s\t\t%d\t\t%f\t\t%d", l.titre, l.auteur, l.editeur, l.categorie, l.langue, &l.anne_publication, &l.prix, &l.quantite) == 8) {
        if (strcmp(l.titre, titre) == 0) {
            fprintf(temp, "%s\t\t%s\t\t%s\t\t%s\t\t%s\t\t%d\t\t%.2f\t\t%d\n", l.titre, l.auteur, l.editeur, l.categorie, l.langue, l.anne_publication, l.prix, nouvelleQuantite);
        } else {
            fprintf(temp, "%s\t\t%s\t\t%s\t\t%s\t\t%s\t\t%d\t\t%.2f\t\t%d\n", l.titre, l.auteur, l.editeur, l.categorie, l.langue, l.anne_publication, l.prix, l.quantite);
        }
    }

    fclose(fp);
    fclose(temp);


    remove("fp.txt");

    rename("temp.txt", "fp.txt");
}

int quantiteDisponible(char *titre) {
    FILE *fp = fopen("fp.txt", "rt");
    if (fp == NULL) {
        printf("Erreur lors de l'ouverture du fichier.\n");
        exit(1);
    }

    livre l;
    rewind(fp);

    while (fscanf(fp, "%s\t\t%s\t\t%s\t\t%s\t\t%s\t\t%d\t\t%f\t\t%d", l.titre, l.auteur, l.editeur, l.categorie, l.langue, &l.anne_publication, &l.prix, &l.quantite) == 8) {
        if (strcmp(l.titre, titre) == 0) {
            fclose(fp);
            return l.quantite;
        }
    }

    fclose(fp);
    return 0;
}


void afficherHistorique() {
    FILE *fp = fopen("historique.txt", "rt");
    if (fp == NULL) {
        printf("L'historique est vide.\n");
        return;
    }

    char titre[100];
    int quantiteEmpruntee;
    char nomEtudiant[100];
    char idEtudiant[100];

    printf("Historique des livres empruntes :\n");
    printf("%-30s %-10s %-15s %-10s\n", "Titre du Livre", "Quantite ", "Nom Etudiant", "ID Etudiant");
    printf("------------------------------- ---------- ----------------- ----------\n");

    rewind(fp);

    while (fscanf(fp, "%s\t\t%d\t\t%s\t\t%s", titre, &quantiteEmpruntee, nomEtudiant, idEtudiant) == 4) {
        printf("%-30s %-10d %-15s %-10s\n", titre, quantiteEmpruntee, nomEtudiant, idEtudiant);
    }

    fclose(fp);
    getch();
}



void ajouterHistorique(char *titre, int quantiteEmpruntee, char *nomEtudiant, char *id) {
    FILE *fp = fopen("historique.txt", "a");
    if (fp == NULL) {
        printf("Erreur lors de l'ouverture de l'historique.\n");
        return;
    }

    fprintf(fp, "%s\t\t%d\t\t%s\t\t%s\n", titre, quantiteEmpruntee, nomEtudiant, id);

    fclose(fp);
}
livre ajouter(livre l){
    FILE* fp=fopen("fp.txt" , "at+");
    if (fp==NULL) {
        printf("Erreur d'ouverture du fichier.\n");
        exit(1);
    }
    int i,n;
    printf("Saisir le nombre de livre a ajouter : ");
    scanf("%d",&n);
    printf("Remarque : appuyer sur l'option '_' s'il ya d'espace : \n ");
    for(i=0;i<n;i++){
  printf("Saisir le titre du livre : "); scanf("%s",l.titre);
  printf("Saisir l'auteur : "); scanf("%s",l.auteur);
  printf("Saisir l'editeur : "); scanf("%s",l.editeur);
  printf("Saisir la categorie : "); scanf("%s",l.categorie);
  printf("Saisir la langue : "); scanf("%s",l.langue);
  printf("Saisir l'anne de publication : "); scanf("%d",&l.anne_publication);
  printf("Saisir le prix : "); scanf("%f",&l.prix);
  printf("Saisir la quantite : "); scanf("%d",&l.quantite);
  fseek(fp,0,SEEK_END);
  fprintf(fp, "%s\t\t%s\t\t%s\t\t%s\t\t%s\t\t%d\t\t%.2f\t\t%d\n",l.titre,l.auteur,l.editeur,l.categorie,l.langue,l.anne_publication,l.prix, l.quantite);
  printf("Vous avez ajouter avec succes\n");}
  fclose(fp);
  getch();
  return l;
}

void modifier(livre *l) {
    livre a;
    int t = 0;
    char choix[10];
    char c;
    FILE *fp = fopen("fp.txt", "rt+");
    FILE *temp = fopen("temp.txt", "wt+");

    if (fp == NULL || temp == NULL) {
        printf("Erreur d'ouverture du fichier.\n");
        exit(1);
    }

    printf("Vous avez le droit de modifier juste le prix et la categorie :\n");
    printf("Entrez le titre du livre a modifier : ");
    scanf("%s", a.titre);

    while (fscanf(fp, "%s\t\t%s\t\t%s\t\t%s\t\t%s\t\t%d\t\t%f\t\t%d", l->titre, l->auteur, l->editeur, l->categorie, l->langue, &l->anne_publication, &l->prix ,&l->quantite) == 8) {
        if (strcmp(l->titre, a.titre) == 0) {
            printf("Vous voulez modifier le prix ou la categorie ou la quantite\n");
            scanf("%s", choix);
            if (strcmp(choix, "prix") == 0) {
                printf("Saisir le prix : ");
                scanf("%f", &a.prix);
                l->prix = a.prix;

            }
            else if (strcmp(choix, "categorie") == 0) {
                printf("Saisir la categorie : ");
                scanf("%s", &a.categorie);
                strcpy(l->categorie,a.categorie);

            }
            else if (strcmp(choix, "quantite") == 0) {
                printf("Saisir la quantite : ");
                scanf("%d", &a.quantite);
                l->quantite = a.quantite;

            }
            else {
                printf("Erreur!1\n");
                modifier(l);
            }


            t = 1;
        }
        fprintf(temp, "%s\t\t%s\t\t%s\t\t%s\t\t%s\t\t%d\t\t%.2f\t\t%d\n", l->titre, l->auteur, l->editeur, l->categorie, l->langue, l->anne_publication, l->prix, l->quantite);
    }


    while (fscanf(fp, "%s\t\t%s\t\t%s\t\t%s\t\t%s\t\t%d\t\t%f\t\t%d\n", l->titre, l->auteur, l->editeur, l->categorie, l->langue, &l->anne_publication, &l->prix, &l->quantite) == 8) {
        fprintf(temp, "%s\t\t%s\t\t%s\t\t%s\t\t%s\t\t%d\t\t%.2f\t\t%d\n", l->titre, l->auteur, l->editeur, l->categorie, l->langue, l->anne_publication, l->prix, l->quantite);
    }

    fclose(fp);
    fclose(temp);

    if (t == 0){
        printf("Livre '%s' ne se trouve pas dans la bibliotheque.\n", a.titre);
        printf("Veuillez ressayer une fois de plus? [Y/N] : ");
        scanf(" %c", &c);

         if((c == 'Y') || (c == 'y'))
           modifier(l);
         else
           printf("Retour au menu\n");
     }



    else {
        remove("fp.txt");
        rename("temp.txt", "fp.txt");
        printf("Modification effectuee avec succes.\n");

    }
    getch();
    fclose(fp);
}


void supprimer (livre l){
 livre a;
 int t=0;
 char c;
FILE *fp = fopen("fp.txt", "rt+");
FILE *temp = fopen("temp.txt", "wt+");
if (fp == NULL || temp == NULL) {
printf("Erreur d'ouverture du fichier.\n");
exit(1);
}
 printf("Entrez le titre du livre a supprimer :  "); scanf("%s",a.titre);
   while(fscanf(fp, "%s\t\t%s\t\t%s\t\t%s\t\t%s\t\t%d\t\t%f\t\t%d",l.titre,l.auteur,l.editeur,l.categorie,l.langue,&l.anne_publication,&l.prix,&l.quantite) == 8){
   if(strcmp(l.titre,a.titre)==0){
    t++;
    continue;
    }
   else
    fprintf(temp, "%s\t\t%s\t\t%s\t\t%s\t\t%s\t\t%d\t\t%.2f\t\t%d\n", l.titre, l.auteur, l.editeur, l.categorie, l.langue, l.anne_publication, l.prix ,l.quantite);
   }
   fclose(fp);
    fclose(temp);
    remove("fp.txt");
    rename("temp.txt","fp.txt");
     if (t == 0){
        printf("Livre '%s' ne se trouve pas dans la bibliotheque.\n", a.titre);
        printf("Veuillez ressayer une fois de plus? [Y/N] : ");
scanf(" %c", &c);

if((c == 'Y') || (c == 'y'))
    supprimer(l);
else
    printf("Retour au menu\n");
     }
     else
        printf("Vous avez supprimer avec succes!\n");

    getch();

}
void afficherLoi (){
    system("cls");
    system("color C0");
    char c[100];
    FILE *f = fopen("loi.txt", "at+");
    rewind(f);
    printf("Liste des lois de la bibliothèque :\n");
    if (f == NULL) {
        perror("Erreur lors de l'ouverture du fichier");
        return;
    }

    while (fgets(c, 100, f) != NULL) {
        printf("%s", c);
    }
    getch();
    fclose(f);


}


void ajouterLoi() {
    system("cls");
    system("color C0");
    char c[200];
    FILE *f = fopen("loi.txt", "at+");
    rewind(f);
    if (f == NULL) {
        printf("Erreur lors de l'ouverture du fichier");
        return;
    }

    fflush(stdin);
    printf("Saisir la loi a ajouter (appuyez sur Entrée pour terminer) : ");
    fgets(c, sizeof(c), stdin);
    size_t len = strlen(c);
    if (len > 0 && c[len - 1] == '\n') {
        c[len - 1] = '\0';
    }

    fprintf(f, "%s\n", c);

    printf("Vous avez ajoute avec succes\n");
    getch();
    fclose(f);
}


void supprimerLoi() {
    system("cls");
    system("color C0");
    char ligne[200];
    int trouve = 0;
    char recherche[100];
    FILE *f = fopen("loi.txt", "at+");
    FILE *tem = fopen("temp.txt", "at+");

    if (f == NULL || tem == NULL) {
        printf("Erreur lors de l'ouverture des fichiers");
        return;
    }

    printf("Saisir une partie de la loi a supprimer : ");
    fflush(stdin);
    gets(recherche);
    while (fgets(ligne, sizeof(ligne), f) != NULL) {
        if (strstr(ligne, recherche) != NULL) {
            trouve = 1;
        } else {
            fputs(ligne, tem);
        }
    }

    fclose(f);
    fclose(tem);
    remove("loi.txt");
    rename("temp.txt", "loi.txt");

    if (trouve) {
        printf("La loi a ete supprimee avec succes\n");
    } else {
        printf("Aucune loi trouvee pour la suppression.");
    }

    getch();
}


void rechercherLoi() {
    system("cls");
    system("color C0");
    char ligne[200];
    char recherche[100];
    FILE *f = fopen("loi.txt", "rt");

    if (f == NULL) {
        printf("Erreur lors de l'ouverture du fichier");
        return;
    }

    printf("Saisir une partie de la loi a rechercher : ");
    fflush(stdin);
    gets(recherche);

    int trouve = 0;

    while (fgets(ligne, sizeof(ligne), f) != NULL) {
        if (strstr(ligne, recherche) != NULL) {
            printf("Loi trouvee : %s", ligne);
            trouve = 1;
        }
    }

    fclose(f);

    if (!trouve) {
        printf("Aucune loi trouvee pour la recherche specifiee.");
    }

    getch();
}


int main()
{
    int a,n,x;
    int b=0;
    char d,m;
    livre l;
    char c[100];
    FILE *fp=fopen("fp.txt","at+");
    system("color 80");
    printf("\n************************************************************************************************************\n");
    printf("\n************************************************************************************************************\n");
    printf("\n****************************                                          **************************************\n");
    printf("\n****************************              Bibliothèque de ENSAH       **************************************\n");
    printf("\n****************************                                          **************************************\n");
    printf("\n****************************                                          **************************************\n");
    printf("\n************************************************************************************************************\n");
    printf("\n************************************************************************************************************\n");
    printf("\n\n\n\n\n\t\t\t1_Etudiant\t\t\t\t\t2_Administrateur\n\n\n\n");
    printf("Veuiller choisisser : ");
    scanf("%d",&a);
    if (a==1) {
            printf("Saisir votre prenom: ");
            scanf("%s",c);
            while (1){

  	system("cls");
  	system("color C0");
    printf("\n************************************************************************************************************\n");
    printf("\n************************************************************************************************************\n");
    printf("\n****************************                                          **************************************\n");
    printf("\n\t\t\t\t\t       Bonjour %s                 \t\t\t\t\t\n",c);
    printf("\n****************************                                          **************************************\n");
    printf("\n****************************                                          **************************************\n");
    printf("\n************************************************************************************************************\n");
    printf("\n************************************************************************************************************\n");
    printf("1. Afficher les Livres\n");
    printf("2. Rechercher un Livre\n");
    printf("3. emprunter\n");
    printf("4. Historique\n");
    printf("5. Les lois\n");
    printf("6. Quitter\n");
    printf("votre choix: ");
    scanf(" %c", &d);
     system("cls");
     system("color 60");
  	switch ( d ){
  	case '1': affiche();
            break;
    case '2': recherche (l);
            break;
     case '3':
            emprunter();
               break ;
    case '4':
            afficherHistorique();
               break ;

    case '5':afficherLoi();
          break;

    case '6':{
    printf("\n************************************************************************************************************\n");
    printf("\n************************************************************************************************************\n");
    printf("\n****************************                                          **************************************\n");
    printf("\n\t\t\t\t\t       Au revoir              \t\t\t\t\t\n");
    printf("\n****************************                                          **************************************\n");
    printf("\n****************************                                          **************************************\n");
    printf("\n************************************************************************************************************\n");
    printf("\n************************************************************************************************************\n");
    exit(0);}
    default:{
        system("cls");
        system("color A0");
        printf("\n!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
    printf("\n!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
    printf("\n!!!!!!!!!!!!!!!!!!!!!!!!!!!!                                          !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
    printf("\n\t\t\t\t\t       Choix invalide             \t\t\t\t\t\n");
    printf("\n!!!!!!!!!!!!!!!!!!!!!!!!!!!!                                          !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
    printf("\n!!!!!!!!!!!!!!!!!!!!!!!!!!!!                                          *!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
    printf("\n!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
    printf("\n!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
    getch();
    break;
    }

    }
    fclose(fp);

    }

    }






    if (a==2) {
    system("cls");
  	system("color 70");
    n = motDePasse();
   if (n != 1) {

    exit(0);
    }while (1){
  	system("cls");
  	system("color D0");
    printf("\n************************************************************************************************************\n");
    printf("\n************************************************************************************************************\n");
    printf("\n****************************                                          **************************************\n");
    printf("\n\t\t\t\t\t       Bonjour Administrateur              \t\t\t\t\t\n");
    printf("\n****************************                                          **************************************\n");
    printf("\n****************************                                          **************************************\n");
    printf("\n************************************************************************************************************\n");
    printf("\n************************************************************************************************************\n");
    printf("1. Afficher les Livres\n");
    printf("2. Rechercher un Livre\n");
    printf("3. Ajouter livre\n");
    printf("4. Modifier\n");
    printf("5. Supprimer\n");
    printf("6. Parametre\n");
    printf("7. Quitter\n");
    printf("votre choix: ");
     scanf(" %c", &d);
     system("cls");
     system("color 60");
  	switch ( d ){
  	case '1': affiche();
            break;
     case '2':    recherche ( l);

         break;
     case '3' :
        ajouter(l);
        break;
     case '4':
        modifier(&l);
        break;
     case '5':
        supprimer (l);
        break;
    case '6':{
        while(1){
 printf("1. Afficher les lois\n");
 printf("2. Ajouter une loi\n");
 printf("3. Supprimer une loi\n");
 printf("4. Rechercher une loi\n");
 printf("5. Retour au menu principal\n");
 printf("Votre choix : ");
scanf(" %c", &m);
  	switch ( m ){
  	case '1': afficherLoi();
          break;
    case '2' : ajouterLoi ();
           break;
    case '3' : supprimerLoi();
           break;
    case '4' : rechercherLoi();
           break;
    case '5':
            break;
    default:
            printf("Choix invalide\n");
          }

  if (m == '5') {
            break;
        }

        getch();
        system("cls");
  	    system("color 60");

    }
    break;
}

    case '7':{
        printf("\n************************************************************************************************************\n");
    printf("\n************************************************************************************************************\n");
    printf("\n****************************                                          **************************************\n");
    printf("\n\t\t\t\t\t       Au revoir              \t\t\t\t\t\n");
    printf("\n****************************                                          **************************************\n");
    printf("\n****************************                                          **************************************\n");
    printf("\n************************************************************************************************************\n");
    printf("\n************************************************************************************************************\n");
        exit(0);}

    default : {
        printf("\n!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
    printf("\n!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
    printf("\n!!!!!!!!!!!!!!!!!!!!!!!!!!!!                                          !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
    printf("\n\t\t\t\t\t       Choix invalide             \t\t\t\t\t\n");
    printf("\n!!!!!!!!!!!!!!!!!!!!!!!!!!!!                                          !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
    printf("\n!!!!!!!!!!!!!!!!!!!!!!!!!!!!                                          !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
    printf("\n!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
    printf("\n!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
    getch();
    break;
     }

    }
    fclose(fp);

    }}
    return 0;
}


