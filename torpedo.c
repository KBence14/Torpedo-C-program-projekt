#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include<math.h>
#include<string.h>

//Játékosok nevét tároló struktúra
typedef struct 
{ 
    char *elsojatekos;
    char *masodikjatekos;
    int player1point, player2point;
} player;

//Statisztikát tároló lista: játékonként elmenti a játékosok nevét pontszámát és hogy ki nyert
typedef struct statlist
{
    player jatekosok;
    char winner[31];
    struct statlist* next;
}statlist;


//Játékosok nevét létrehozó függvény
player choose_name() 
{
    char jatekos[31]; 
    char x;
    int db = 0;
    player jatekosok;

    
    for (int y = 0; y < 2; y++) 
    {
        printf("Válasszon nevet (maximum 30 karakter): ");
        db = 0;
        
        // Nevek beolvasása karakterenként
        while (1) 
        {
            x = getchar();  // getchar() használata az érvényes bemenethez
            if (x == '\n' || db==30) 
            { break; }

            if (db <= 30) 
            {
                jatekos[db] = x;
                db++;
            }
        }
        jatekos[db] = '\0';  


        if (y == 0) 
        {
            jatekosok.elsojatekos = (char*)malloc((db + 1) * sizeof(char));  
            if (jatekosok.elsojatekos == NULL) 
            {
                return jatekosok; 
            }
            strcpy(jatekosok.elsojatekos, jatekos);  
        } 
        else if (y == 1) 
        {
            jatekosok.masodikjatekos = (char*)malloc((db + 1) * sizeof(char));  
            if (jatekosok.masodikjatekos == NULL) 
            {
                free(jatekosok.elsojatekos);  
                return jatekosok;
            }
            strcpy(jatekosok.masodikjatekos, jatekos);  
        }
    }

    return jatekosok;  
}

void kicsit_nagyra(char *n)
{
    if(*n>='a' && *n<='z')
    {
        *n=*n+('A'-'a');
    }
    //return n;
}

//A hagyományos vagy körpályát létrehozó függvány
char** hagy_kor_palya(char boardtype, int palyanagysag, int *elsosor) {
    int n, p;
    if (boardtype == 'h') //Ha hagyományos a pálya
    {
        //Pálya tényleges nagysága
        switch (palyanagysag) 
        {
            case 1: n = 8; break;
            case 2: n = 16; break;
            case 3: n = 21; break;
            default: n = 8; break;
        }

        // Memóriát foglalunk a pályának
        char** board = (char**)malloc((n-1) * sizeof(char*));
        if (!board) {
            perror("Nem sikerült a memóriafoglalás!");
            return NULL;
        }

        for (int i = 0; i < n-1; i++) {
            board[i] = (char*)malloc(n * sizeof(char));
            if (!board[i]) {
                perror("Nem sikerült a memóriafoglalás!");
                for (int j = 0; j < i; j++) free(board[j]);
                free(board);
                return NULL;
            }
        }

        *elsosor = n-1; //Első sor hossza

        // Feltöltjük a pályát
        for (int i = 0; i < n-1; i++) {
            board[i][0] = 'A' + i;  // Első oszlop abc betűi
            for (int j = 1; j < n; j++) {
                board[i][j] = '~'; 
            }
        }

        return board;
    }
    else if (boardtype == 'k') //Ha kör alakú a pálya
    {
        // Pálya tényleges nagysága
        switch (palyanagysag) 
        {
            case 1: n = 9; p = 2; break;
            case 2: n = 17; p = 4; break;
            case 3: n = 23; p = 7; break;
            default: n = 9; p = 2; break;
        }

        // Memóriát foglalunk a pályának
        char** korpalya = (char**)malloc((n-1) * sizeof(char*));
        if (!korpalya) {
            perror("Nem sikerült a memóriafoglalás!");
            return NULL;
        }

        for (int i = 0; i < n-1; i++) {
            korpalya[i] = (char*)malloc(n * sizeof(char));
            if (!korpalya[i]) {
                perror("Nem sikerült a memóriafoglalás!");
                for (int j = 0; j < i; j++) free(korpalya[j]);
                free(korpalya);
                return NULL;
            }
        }

        *elsosor = n-1;

        // Feltöltjük a pályát
        int masodikvaltozo = p;
        for (int a1 = 0; a1 < n-1; a1++) {
            korpalya[a1][0] = 'A' + a1;
        }

        for (int a2 = 0; a2 < n-1-p; a2++) {
            for (int b2 = 1; b2 < n; b2++) {
                korpalya[a2][b2] = (b2 <= p || b2 > n-p-1) ? '#' : '~'; //Ami nem a kör része az '^' a többi '~'
            }
            if (p > 0) p--;
        }

        p = 1;
        for (int a2 = n-1-masodikvaltozo; a2 < n-1; a2++) {
            for (int b2 = 1; b2 < n; b2++) {
                korpalya[a2][b2] = (b2 <= p || b2 > n-p-1) ? '#' : '~';
            }
            p++;
        }

        return korpalya;
    }

    return NULL;
}

//Kiírja a pályát
void palyakiiras(char** jatekboard, int** hajokboard, int elsosor, int cheat)
{
    // Az első sor kiírása
    printf("   ");
    for(int i=1; i<=elsosor; i++)
    { 
        if(i<10)
        printf("%d  ", i);
        else{
            printf("%d ", i);
        }
    }
    printf("\n");

    // A pálya kiírása
    for (int i = 0; i < elsosor; i++) 
    {
        for (int j = 0; j < elsosor+1; j++) 
        {
            printf("%c  ", jatekboard[i][j]);
        }
        printf("\n");
    }
    //kiírja a hajók helyét
    if(cheat==1)
    {
        printf("\n");
        for(int i=0; i<elsosor+1; i++)
        {
            for(int j=0; j<elsosor+1; j++)
            {
                printf("%d  ", hajokboard[i][j]);
            }
            printf("\n");
        }
    }
}


//Az a függvény amely létrehozza azt a 2D tömbot amelybe a pálya celláinak állapotát tároljuk
//Ugyanaz mint a hagy_kor_palya csak int tömb
int** hajokpalya(char boardtype, int palyanagysag, int *npalyanagysag) 
{
    int n, p;

    //Ha hagyományos a pálya
    if(boardtype=='h')
    {
        switch(palyanagysag)
        {
            case 1: n=8;  break;
            case 2: n=16; break;
            case 3: n=21; break;
        }
        *npalyanagysag=n;

        int** hagyomanyosboard=(int**)malloc((n) *sizeof(int*));
        for(int h=0; h<n; h++)
        {
            hagyomanyosboard[h]=(int*)malloc((n) *sizeof(int));
        }

        for (int i = 0; i < n; i++) 
        {
            hagyomanyosboard[0][i]=9; //Pálya pereme
            hagyomanyosboard[i][0]=9;
        }
        for (int e=1; e<n; e++) 
        {
            for (int j=1; j<n; j++) 
            {
                hagyomanyosboard[e][j]=0; //Pálya játékzónája
            }
        }
        return hagyomanyosboard;
    }

    //Ha köralakú a pálya
    else if(boardtype=='k')
    {
        switch(palyanagysag)
        {
            case 1: n=9; p=2; break; //2 kihagyás
            case 2: n=17; p=4; break; //4 kihagyás
            case 3: n=23; p=7; break; //7kihagyás
        }

        *npalyanagysag=n;
        int** korboard=(int**)malloc((n) *sizeof(int*));
        for(int k=0; k<n; k++)
        {
            korboard[k]=(int*)malloc((n) *sizeof(int));
        }

        int masodikvaltozo=p;
        for(int k1=0; k1<n; k1++)
        {
            korboard[0][k1]=9; //Pálya pereme
            korboard[k1][0]=9;
        }

        for(int a2=1; a2<n-p; a2++)
        {
       
            for(int b2=1; b2<n; b2++)
            {
                if(b2<=p || b2>n-1-p)
                {
                    korboard[a2][b2]=8; //Körön kívüli
                
                }
                else
                {
                    korboard[a2][b2]=0;
                }
            }
            if(p!=0)
            { p--; }
        
        }

        p=1;
        for(int a2=n-masodikvaltozo; a2<n; a2++)
        {
        
            for(int b2=1; b2<n; b2++)
            {
                if(b2<=p || b2>n-1-p)
                {
                    korboard[a2][b2]=8; //Körön kívüli
              
                }
                else
                {
                    korboard[a2][b2]=0;
              
                }
            }
            p++;
        }
        return korboard;
    }
}


//Számgenerátor-ad egy szamot 0 és a kapott szám között
int szamgenerator(int palyanagysag)
{

    srand(time(NULL));
    int random_number = rand() % (palyanagysag-1)+1; 
    return random_number;
}


//A hajókat elrejtő függvény a pálya nagyságától függve
int** elrejtetthajok(int **hajokpalya, int npalyanagysag)
{
    int hajo, ketteshajo=4, harmashajo=2, egyeshajo, x, y;
    int orientation, ship_ID=2;

    switch(npalyanagysag) //pályamérettől függően más a hajók száma
    {
        case 8: hajo=6; break;
        case 9: hajo=6; break;
        case 16: hajo=11; break;
        case 17: hajo=11; break;
        case 21: hajo=12; break;
        case 23: hajo=12; break;
    }
    switch(hajo) // annak a száma, hogy hány egy cellás hajó van
    {
        case 6: egyeshajo=6; break;
        case 11: egyeshajo=7; break;
        case 12: egyeshajo=6; break;
    }
    if(hajo==12) 
    {
    while(harmashajo>0)
    {
        x=szamgenerator(npalyanagysag);
        y=szamgenerator(npalyanagysag);
        orientation = rand() % 2; //0=horizontális 1=vertikális
        if(orientation==1 && hajokpalya[x][y]==0 && hajokpalya[x+1][y]==0 && hajokpalya[x-1][y]==0)
        {
            hajokpalya[x][y]=hajokpalya[x+1][y]=hajokpalya[x-1][y]=ship_ID;
            harmashajo--; ship_ID++;
        }              
        else if(orientation==0 && hajokpalya[x][y-1]==0 && hajokpalya[x][y]==0 && hajokpalya[x][y+1]==0)
        {
            hajokpalya[x][y-1]=hajokpalya[x][y]=hajokpalya[x][y+1]=ship_ID;
            harmashajo--; ship_ID++;

        }
    }
    }

    if(hajo>6)
    {
    while(ketteshajo>0)
    {
        x=szamgenerator(npalyanagysag);
        y=szamgenerator(npalyanagysag);
        orientation = rand() % 2; //0=horizontális 1=vertikális
        if(orientation==1 && hajokpalya[x][y]==0 && hajokpalya[x+1][y]==0)
        {
            hajokpalya[x][y]=hajokpalya[x+1][y]=ship_ID;
            ketteshajo--; ship_ID++;
        }              
        else if(orientation==0 && hajokpalya[x][y]==0 && hajokpalya[x][y-1]==0)
        {
            hajokpalya[x][y]=hajokpalya[x][y-1]=ship_ID;
            ketteshajo--; ship_ID++;
        }
    }
    }

    for(int i=0; i<egyeshajo; i++)
    {
        x=szamgenerator(npalyanagysag);
        y=szamgenerator(npalyanagysag);
        if(hajokpalya[x][y]==0)
        {
            hajokpalya[x][y]=1;
        }
        else{i--;}
    }
    
    return hajokpalya;
}

//A kapott sorok betűit átváltja azaz megadja hogy az a 2D tömb melyik sora
int sor_atvaltas(char** jatekboard, int npalyameret, char sor)
{
    //kicsit_nagyra(&sor);

    for(int i=0; i<npalyameret-1; i++)
    {
        if(jatekboard[i][0]==sor)
        { return i; }
    }
}


//A függvény leellenőrzi hogy el van-e süllyesztve a hajó
int is_ship_sunk(int **hajokpalya, int npalyanagysag, int ship_id) 
{
    int n=1; //Ha el van süllyesztve
    for (int x = 0; x < npalyanagysag; x++) 
    {
        for (int y = 0; y < npalyanagysag; y++) 
        {
            if (hajokpalya[x][y] == ship_id) 
            {
                n=0; //Ha még nincs teljesen elsüllyesztve
            }
        }
    }
    return n;  
}

//Lövést kezelő függvény
void shoot(int** hajokboard, char** jatekboard, int x, int y, int npalyanagysag, player *jatekosok, int *turn)
{
    x=x+1;
    if(hajokboard[x][y]==9 || hajokboard[x][y]==8)
    {
        printf("Érvénytelen lövés, próbálj újra!\n");
    }
    else if(hajokboard[x][y]==0)
    {
        printf("Sikertelen lövés!\n");
        jatekboard[x-1][y]='O';
        if(*turn==1)
        { *turn=2; }
        else if(*turn==2)
        { *turn=1; }
    }
    else if(hajokboard[x][y]==1)
    {
        printf("Találat! +1pont\n");
        hajokboard[x][y]=-1;
        jatekboard[x-1][y]='X';
        if(*turn==1)
        {
            (jatekosok->player1point)++;
        }
        else if(*turn==2)
        {
            (jatekosok->player2point)++;
        }
    }
    else if(hajokboard[x][y]==-1)
    {
        printf("Egyszer már lőttek ide. Próbálja újra!\n");
    }
    else if(hajokboard[x][y]>=2 && hajokboard[x][y]!=9 && hajokboard[x][y]!=8)
    {
        if(is_ship_sunk(hajokboard, npalyanagysag, hajokboard[x][y])==0)
        {
            printf("Talált, süllyedt! +2pont\n");
            jatekboard[x-1][y]='X';
            if(*turn==1)
            {
                (jatekosok->player1point)=(jatekosok->player1point)+2;
            }
            else if(*turn==2)
            {
                (jatekosok->player2point)=(jatekosok->player2point)+2;
            }
        }
        else
        {
            printf("Találat!\n");
            jatekboard[x-1][y]='X';
        }
    }
}


void nyertes(player jatekosok, statlist** head) 
{
    statlist* mozgo = *head;

    // Ha a lista üres, inicializáljuk a head-et
    if (*head == NULL) 
    {
        *head = (statlist*)malloc(sizeof(statlist));
        if (*head == NULL) {
            printf("Memóriafoglalási hiba!\n");
            return;
        }
        (*head)->jatekosok = jatekosok;
        (*head)->next = NULL;
        strcpy((*head)->winner, ""); // Alapértelmezett érték
        mozgo = *head;
    } 
    else 
    {
        // Mozogjunk a lista végére
        while (mozgo->next != NULL) {
            mozgo = mozgo->next;
        }

        // Új elem létrehozása
        statlist* newelem = (statlist*)malloc(sizeof(statlist));
        if (newelem == NULL) {
            printf("Memóriafoglalási hiba!\n");
            return;
        }
        mozgo->next = newelem;
        newelem->jatekosok = jatekosok;
        newelem->next = NULL;
        mozgo = newelem;
    }

    // Győztes meghatározása
    if (jatekosok.player1point > jatekosok.player2point) 
    {
        printf("A győztes %s!\n\n", jatekosok.elsojatekos);
        strcpy(mozgo->winner, jatekosok.elsojatekos);
        strcat(mozgo->winner, " győzött");
    } 
    else if (jatekosok.player1point < jatekosok.player2point) 
    {
        printf("A győztes %s!\n\n", jatekosok.masodikjatekos);
        strcpy(mozgo->winner, jatekosok.masodikjatekos);
        strcat(mozgo->winner, " győzött");
    } 
    else 
    {
        printf("Döntetlen!\n\n");
        strcpy(mozgo->winner, "Döntetlen");
    }
}


//Ellenerőzi hogy el van-e süllyesztve az összes hajó
int all_ships_sunken(int** hajokpalya, int npalyanagysag)
{
    int n=1; //Ha még folytatódik a játék
    for(int x=0; x<npalyanagysag; x++)
    {
        for(int y=0; y<npalyanagysag; y++)
        {
            if(hajokpalya[x][y]!=0 && hajokpalya[x][y]!=-1 && hajokpalya[x][y]!=8 && hajokpalya[x][y]!=9)
            {  n=0; } //Ha vége a játéknak
        }
    }
    return n;  
}

// Függvény ami  elmenti a játékot
int save_game(char *filename, player jatekosok, char **jatekboard, int **hajokboard, int npalyanagysag, int turn, int elsosor) 
{
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Nem sikerült megnyitni a fájlt.\n");
        return 0; 
    }

    // Elmenti a pálya nagyságát
    fprintf(file, "%d\n", npalyanagysag);

    // Elmenti a játékpályát
    for (int i = 0; i < npalyanagysag - 1; i++) {
        for (int j = 0; j < npalyanagysag; j++) {
            fprintf(file, "%c", jatekboard[i][j]);
        }
    }
    fprintf(file, "\n");

    // Elmenti a hajópályát
    for (int i = 0; i < npalyanagysag; i++) {
        for (int j = 0; j < npalyanagysag; j++) {
            fprintf(file, "%d ", hajokboard[i][j]);
        }
    }
    fprintf(file, "\n");
    
    //Elmenti az első játékos nevét
    fprintf(file, "%d\n", strlen(jatekosok.elsojatekos)+1);
    fprintf(file, "%s\n", jatekosok.elsojatekos);
    //Elmenti az első játékos nevét
    fprintf(file, "%d\n", strlen(jatekosok.masodikjatekos)+1);
    fprintf(file, "%s\n", jatekosok.masodikjatekos);
    //Elmenti a játékosok pontjait
    fprintf(file, "%d\n", jatekosok.player1point);
    fprintf(file, "%d\n", jatekosok.player2point);
    
    // Elmenti a turn-t és az elsősort
    fprintf(file, "%d\n", turn);
    fprintf(file, "%d\n", elsosor);

    fclose(file);
    printf("A játék sikeresen el lett mentve!\n");
    return 1; 
}

//Ez a függvény menti el a betöltött játékot
int load_game(char *filename, player *jatekosok, char ***jatekboard, int ***hajokboard, int *npalyanagysag, int *turn, int *elsosor) 
{
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Nem sikerült megnyitni a fájlt.\n");
        return 0; 
    }
    
    int hossz1, hossz2;

    // Betölti a pálya nagyságát
    if (fscanf(file, "%d", npalyanagysag) != 1) {
        printf("Hiba: nem sikerült beolvasni a pálya méretét.\n");
        fclose(file);
        return 0;
    }

    // Memóriát foglal a pályához
    *jatekboard = (char **)malloc((*npalyanagysag-1) * sizeof(char*));
    for (int i = 0; i < *npalyanagysag-1; i++) {
        (*jatekboard)[i] = (char *)malloc((*npalyanagysag) * sizeof(char));
    }

    // Betölti a pályát
    fgetc(file); // Tisztítja az esetleges újvonalat
    for (int i = 0; i < *npalyanagysag-1; i++) {
        for (int j = 0; j < *npalyanagysag; j++) {
            fscanf(file, "%c", &(*jatekboard)[i][j]);
        }
    }

    // Memóriát foglal a hajópályához
    *hajokboard = (int **)malloc((*npalyanagysag) * sizeof(int *));
    for (int i = 0; i < *npalyanagysag; i++) {
        (*hajokboard)[i] = (int *)malloc((*npalyanagysag) * sizeof(int));
    }

    // Betölti a hajópályát
    for (int i = 0; i < *npalyanagysag; i++) {
        for (int j = 0; j < *npalyanagysag; j++) {
            fscanf(file, "%d", &(*hajokboard)[i][j]);
        }
    }

    //Első játékos neve
    fscanf(file, "%d", &hossz1);
    fgets((char[2]){0}, 2, file);
    jatekosok->elsojatekos = (char *)malloc((hossz1) * sizeof(char));
    if (jatekosok->elsojatekos == NULL) {
        printf("Nem sikerült lefoglalni a memóriát.\n");
        fclose(file);
        return 0;
    }
    fgets(jatekosok->elsojatekos, hossz1, file);
    jatekosok->elsojatekos[strcspn(jatekosok->elsojatekos, "\n")] = '\0';
    
    //Második játékos neve
    fscanf(file, "%d", &hossz2);
    fgets((char[2]){0}, 2, file);
    jatekosok->masodikjatekos = (char *)malloc((hossz2) * sizeof(char));
    if (jatekosok->masodikjatekos == NULL) {
        printf("Nem sikerült lefoglalni a memóriát.\n");
        fclose(file);
        return 0;
    }
    fgets(jatekosok->masodikjatekos, hossz2, file);
    jatekosok->masodikjatekos[strcspn(jatekosok->masodikjatekos, "\n")] = '\0';

    //Játékosok pontjai
    fscanf(file, "%d", &(jatekosok->player1point));
    fscanf(file, "%d", &(jatekosok->player2point));

    // Betölti a turn-t és az első sort
    fscanf(file, "%d", turn);
    fscanf(file, "%d", elsosor);
    fgetc(file);

    fclose(file);
    printf("Sikeresen be lett töltve a játék!\n");
    return 1;
}


void play_game(int** hajokboard, char** jatekboard, int npalyanagysag, player* jatekosok, int* turn, int elsosor) 
{
    char sor;
    int oszlop, atvaltottoszlop;
    int cheat=0;
    while (all_ships_sunken(hajokboard, npalyanagysag) == 0) 
    {
        // Játékosok pontjainak és pályának kiírása
        printf("%s: %d pont vs %s: %d pont\n", jatekosok->elsojatekos, jatekosok->player1point, jatekosok->masodikjatekos, jatekosok->player2point);
        printf("Mentéshez írja be: #1\nA kilépéshez írja be: #2\nHajók megtekintéséhez nyomja meg: #3\n");
        palyakiiras(jatekboard, hajokboard, elsosor, cheat);

        if (*turn == 1) 
        {
            printf("%s következik!\nVálasszon mezőt:  ", jatekosok->elsojatekos);
        } 
        else if (*turn == 2) 
        {
            printf("%s következik!\nVálasszon mezőt:  ", jatekosok->masodikjatekos);
        }

        do 
        {
            if (scanf("  %c %d", &sor, &oszlop) != 2) 
            {
                printf("Hibás bemenet! Próbálja újra:   ");
                while (getchar() != '\n'); // Rossz bemenet eltávolítása
                continue;
            }
            if(sor=='#' && (oszlop==1 || oszlop==2 || oszlop==3))
            { break; }

            else if (sor < 'A' || sor >= 'A' + elsosor || oszlop < 1 || oszlop > elsosor) 
            {
                printf("Hibás bemenet! Próbálja újra: ");
            } 
            else 
            { break; /* Helyes bemenet*/ }
        } while (1);
        while (getchar() != '\n'); // Bemenet törlése

        // Játék mentése, a kilépés, és az elrejtett hajók megtekinteléhez szükséges kódok
        if (sor=='#' && oszlop==1) 
        {
            save_game("saved_game.txt", *jatekosok, jatekboard, hajokboard, npalyanagysag, *turn, elsosor);
            break;
            while (getchar() != '\n'); // Bemenet törlése
        }
        else if(sor=='#' && oszlop==2)
        { printf("Kilépett a játékból.\n\n"); break; }

        else if(sor=='#' && oszlop==3)
        { 
            if(cheat==0) { cheat=1; }
            else{ cheat=0; }
        }
        if(sor!='#')
        {
            // Oszlop átváltása és lövés végrehajtása
            atvaltottoszlop = sor_atvaltas(jatekboard, npalyanagysag, sor);
            shoot(hajokboard, jatekboard, atvaltottoszlop, oszlop, npalyanagysag, jatekosok, turn);
        }
    }
    return;
}

void new_game(player* jatekosok, int*** hajokboard, char*** jatekboard, int* npalyanagysag, int* elsosor) 
{
    char boardtype;
    int palyanagysag;

    // Játékosok nevének kiválasztása
    *jatekosok = choose_name(*jatekosok);

    // Pályatípus kiválasztása
    printf("Válassza ki a pálya típusát. Hagyományos(h) vagy kör alakú(k):\n");
    while (scanf(" %c", &boardtype) != 1 || (boardtype != 'h' && boardtype != 'k')) 
    {
        printf("Rossz válasz. Próbáld újra: ");
        while (getchar() != '\n'); // Bemenet törlése
    }

    // Pályaméret kiválasztása
    printf("Válasszon pályaméretet (1, 2, 3):\n");
    while (scanf("%d", &palyanagysag) != 1 || (palyanagysag != 1 && palyanagysag != 2 && palyanagysag != 3)) 
    {
        printf("Rossz válasz. Próbáld újra: ");
        while (getchar() != '\n'); // Bemenet törlése
    }

    // Játékpálya és hajókat rejtő pálya létrehozása
    *jatekboard = hagy_kor_palya(boardtype, palyanagysag, elsosor);
    *hajokboard = hajokpalya(boardtype, palyanagysag, npalyanagysag);

    // Hajók elrejtése
    elrejtetthajok(*hajokboard, *npalyanagysag);
}

//Felszabadítja az összes lefoglalt memóriát
void free_game(player* jatekosok, char** jatekboard, int elsosor, int** hajokboard, int npalyanagysag, statlist* head) 
{
    free(jatekosok->elsojatekos); jatekosok->elsojatekos=NULL;
    free(jatekosok->masodikjatekos); jatekosok->masodikjatekos=NULL;

    for (int i = 0; i < elsosor; i++) {
        free(jatekboard[i]);
        jatekboard[i]=NULL;
    }
    free(jatekboard); jatekboard=NULL;

    for (int i = 0; i < npalyanagysag; i++) {
        free(hajokboard[i]);
        hajokboard[i]=NULL;
    }
    free(hajokboard); hajokboard=NULL;

    statlist* mozgo=head;
    while(mozgo!=NULL)
    {
        statlist* next=mozgo->next;
        free(mozgo);
        mozgo=next;
    }
}

void statisztika(statlist* head)
{
    statlist* mozgo=head;
    if(head==NULL)
    { printf("Még nem volt lejátszott meccs.\n\n"); return; }

    for(mozgo; mozgo!=NULL; mozgo=mozgo->next)
    {
        printf("%s: %d pont vs %s: %d pont | Eredmény: %s\n", mozgo->jatekosok.elsojatekos, mozgo->jatekosok.player1point, mozgo->jatekosok.masodikjatekos, mozgo->jatekosok.player2point, mozgo->winner);
    }
    printf("\n");
}

//A főprogram
int main()
{
    int palyanagysag, elsosor, npalyanagysag, v=0, voltmarjatek=0; //npalyanaygsag=a pálya tényleges méretei
    int turn=1; //1=egyes játékos következik, 2=kettes játékos következik
    char** jatekboard=NULL; int** hajokboard=NULL;
    player jatekosok;
    statlist *head=NULL;

    while(1)
    {
        printf("1. Új játék kezdés.\n2. Folytat egy elmentett játékot.\n3. Kilépés.\n4. Statisztika megtekintése.\n");
        int newload;
        while(scanf("%d", &newload)!=1 || (newload!=1 && newload!=2 && newload!=3 && newload!=4))
        {
            printf("Hibás válasz. Próbálja újra:");
            while(getchar() != '\n');
        }
        while(getchar() != '\n');
        
        if(newload==4) //Megmutatja az előző játékok eredményét
        {
            if(head!=NULL)
            statisztika(head);
            else{
                printf("Még nincs lejástszott mérkőzés\n\n");
            }
        }
        
        //kilép a játékból
        else if(newload==3)
        { break; }

        //Betölt egy elmentett játékot
        else if(newload==2) 
        {
            voltmarjatek=1;
            if("saved_game.tx"==NULL) //Ha nincs elmentve játék
            { 
                printf("Még nincsen elmentett játék!\n"); 
            }
            if(v==1)
            { free_game(&jatekosok, jatekboard, elsosor, hajokboard, npalyanagysag, head); }
            load_game("saved_game.txt", &jatekosok, &jatekboard, &hajokboard, &npalyanagysag, &turn, &elsosor);
            while (getchar() != '\n'); // Bemenet törlése
        }

        // Létrehoz egy új játékot->választunk nevet, pályát és elrejtjük a hajókat
        else if(newload==1)
        {
            v=1; voltmarjatek=1;
            new_game(&jatekosok, &hajokboard, &jatekboard, &npalyanagysag, &elsosor);
            while (getchar() != '\n'); // Bemenet törlése
        }

        if(newload==1 || newload==2) //Csak akkor végzi el ha új játékot kezdünk vagy betöltünk egyet
        {
            play_game(hajokboard, jatekboard, npalyanagysag, &jatekosok, &turn, elsosor);
            while (getchar() != '\n'); // Bemenet törlése

            if(all_ships_sunken(hajokboard, npalyanagysag)==1) //Ellenőrzi, hogy végig lett-e játszva
            { 
                nyertes(jatekosok, &head); //Kiírja a nyertest
            }
        }
    }

    if(voltmarjatek==1)
    { free_game(&jatekosok, jatekboard, elsosor, hajokboard, npalyanagysag, head); }

    return 0;
}