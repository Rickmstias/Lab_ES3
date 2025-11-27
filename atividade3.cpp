#include <iostream>
#include <cstdlib> 
#include <ctime>   
#include <limits>  

using namespace std;

class Ordem {
private:
    int *Lista;
    int tam;

    bool Vazia();

public:
    Ordem();
    ~Ordem();

    void Entrada(int n);
    void Aleatorio(int n); 
    void Saida();          

    void Bubble(int n);
    void Insertion(int n);
    void Selection(int n);

    void Intercala(int p, int q, int r);
    int Separa(int p, int r);

    void Merge(int p, int r);
    void Quick(int p, int r);

    int MenuOrdenar();
    int getTamanho() { return tam; } 
};


// IMPLEMENTAÇÃO DOS MÉTODOS
Ordem::Ordem() {
    Lista = NULL;
    tam = 0;
}

Ordem::~Ordem() {
    if (Lista != NULL) {
        delete[] Lista;
    }
}

bool Ordem::Vazia() {
    if (tam <= 0 || Lista == NULL) {
        cout << "\n[ERRO] A lista esta vazia! Insira dados primeiro.\n";
        system("pause");
        return true;
    }
    return false;
}

void Ordem::Entrada(int n) {
    if (Lista != NULL) delete[] Lista;

    tam = n;
    Lista = new int[tam];

    cout << "\n----------------------------------\n";
    cout << " Digite os " << n << " valores:\n";
    cout << "----------------------------------\n";
    for (int i = 0; i < n; i++) {
        cout << "Valor " << (i + 1) << ": ";
        cin >> Lista[i];
    }
    cout << "\n[SUCESSO] Dados inseridos!\n";
}

void Ordem::Aleatorio(int n) {
    if (Lista != NULL) delete[] Lista;

    tam = n;
    Lista = new int[tam];
    srand(time(NULL));

    for (int i = 0; i < n; i++)
        Lista[i] = rand() % 100; 

    cout << "\n[SUCESSO] Vetor gerado aleatoriamente com " << n << " elementos!\n";
}

void Ordem::Saida() {
    if (Vazia()) return;

    cout << "\n----------------------------------\n";
    cout << " VETOR ATUAL: ";
    for (int i = 0; i < tam; i++)
        cout << "[" << Lista[i] << "] ";
    cout << "\n----------------------------------\n";
}

// --- ALGORITMOS DE ORDENAÇÃO ---

void Ordem::Bubble(int n) {
    if (Vazia()) return;
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (Lista[j] > Lista[j + 1])
                swap(Lista[j], Lista[j + 1]);
    cout << "\n[INFO] Ordenacao Bubble Sort concluida.\n";
}

void Ordem::Insertion(int n) {
    if (Vazia()) return;
    for (int i = 1; i < n; i++) {
        int key = Lista[i];
        int j = i - 1;
        while (j >= 0 && Lista[j] > key) {
            Lista[j + 1] = Lista[j];
            j--;
        }
        Lista[j + 1] = key;
    }
    cout << "\n[INFO] Ordenacao Insertion Sort concluida.\n";
}

void Ordem::Selection(int n) {
    if (Vazia()) return;
    for (int i = 0; i < n - 1; i++) {
        int menor = i;
        for (int j = i + 1; j < n; j++)
            if (Lista[j] < Lista[menor])
                menor = j;
        swap(Lista[i], Lista[menor]);
    }
    cout << "\n[INFO] Ordenacao Selection Sort concluida.\n";
}

void Ordem::Intercala(int p, int q, int r) {
    int n1 = q - p + 1;
    int n2 = r - q;
    int *L = new int[n1];
    int *R = new int[n2];

    for (int i = 0; i < n1; i++) L[i] = Lista[p + i];
    for (int j = 0; j < n2; j++) R[j] = Lista[q + 1 + j];

    int i = 0, j = 0, k = p;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) Lista[k++] = L[i++];
        else Lista[k++] = R[j++];
    }
    while (i < n1) Lista[k++] = L[i++];
    while (j < n2) Lista[k++] = R[j++];

    delete[] L;
    delete[] R;
}

void Ordem::Merge(int p, int r) {
    if (p < r) {
        int q = (p + r) / 2;
        Merge(p, q);
        Merge(q + 1, r);
        Intercala(p, q, r);
    }
}

int Ordem::Separa(int p, int r) {
    int x = Lista[r];
    int i = p - 1;
    for (int j = p; j < r; j++) {
        if (Lista[j] <= x) {
            i++;
            swap(Lista[i], Lista[j]);
        }
    }
    swap(Lista[i + 1], Lista[r]);
    return i + 1;
}

void Ordem::Quick(int p, int r) {
    if (p < r) {
        int q = Separa(p, r);
        Quick(p, q - 1);
        Quick(q + 1, r);
    }
}

// MENU 
int Ordem::MenuOrdenar() {
    int Opc;
    system("cls"); 

    cout << "=============================================\n";
    cout << "          SISTEMA DE ORDENACAO         \n";
    cout << "=============================================\n";
    cout << " [1] INSERIR DADOS MANUALMENTE\n";
    cout << " [2] GERAR DADOS ALEATORIOS\n";
    cout << "---------------------------------------------\n";
    cout << " [3] BUBBLE SORT\n";
    cout << " [4] INSERTION SORT\n";
    cout << " [5] SELECTION SORT\n";
    cout << " [6] MERGE SORT\n";
    cout << " [7] QUICK SORT\n";
    cout << "---------------------------------------------\n";
    cout << " [0] SAIR\n";
    cout << "=============================================\n";
    cout << " ESCOLHA UMA OPCAO: ";

    cin >> Opc;

    // Tratamento de erro 
    if(cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return -1; 
    }

    return Opc;
}

// PROGRAMA PRINCIPAL
int main() {
    Ordem obj;
    int opc, n;

    do {
        opc = obj.MenuOrdenar();
        int tamAtual = obj.getTamanho();

        switch (opc) {
        case 1:
            cout << "\nQuantos valores deseja inserir? ";
            cin >> n;
            obj.Entrada(n);
            break;

        case 2:
            cout << "\nQuantos valores aleatorios gerar? ";
            cin >> n;
            obj.Aleatorio(n);
            break;

        case 3:
            obj.Bubble(tamAtual);
            obj.Saida();
            break;

        case 4:
            obj.Insertion(tamAtual);
            obj.Saida();
            break;

        case 5:
            obj.Selection(tamAtual);
            obj.Saida();
            break;

        case 6:
            if (tamAtual > 0) {
                obj.Merge(0, tamAtual - 1);
                cout << "\n[INFO] Ordenacao Merge Sort concluida.\n";
                obj.Saida();
            } else {
                cout << "\n[ERRO] Lista vazia.\n";
            }
            break;

        case 7:
            if (tamAtual > 0) {
                obj.Quick(0, tamAtual - 1);
                cout << "\n[INFO] Ordenacao Quick Sort concluida.\n";
                obj.Saida();
            } else {
                cout << "\n[ERRO] Lista vazia.\n";
            }
            break;

        case 0:
            cout << "\nEncerrando o programa... Ate logo!\n";
            break;

        case -1:
            cout << "\n[ERRO] Entrada invalida! Digite apenas numeros.\n";
            break;

        default:
            cout << "\n[ERRO] Opcao invalida!\n";
        }

        if (opc != 0) {
            cout << "\n";
            system("pause");
        }

    } while (opc != 0);

    return 0;
}