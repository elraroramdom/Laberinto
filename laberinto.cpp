#include <iostream>  //libreria estandar de c++
using namespace std; // sirve para no colocar std cada vez que vamos a utilizar una funcion de la libreria
#include <vector>
#include <algorithm>
#include <random>

//definimos la clase laberinto donde ira toda la logica de generacion, resolucion, etc
class Laberinto
{
private:
    ////////////////atributos privados////////////////

    int tamanho; //tamanho de la matriz (cuadrada)
    vector<vector<string>> matriz; //definimos la matriz
    pair<int, int> entrada, salida; //definimos dos pares, uno para la posicion de la entrada y otro para la salida 

    ////////////////metodos privados////////////////

    //metodo para inicializar y generar la matriz
    void inicializacionMatriz(){
        //inicializamos la matriz con paredes
        matriz.assign(tamanho, vector<string>(tamanho, "🟥"));

        //decidimos una posicion inicial de la matriz, para apartir de ahi, ir generando el laberinto
        int fila_celda_inicial = 0;
        int columna_celda_inicial = 0;

        //llamamos a la funcion para generar el laberinto
        generarLaberinto(fila_celda_inicial, columna_celda_inicial);

        matriz[0][0]="🟣";
        matriz[tamanho-1][tamanho-1]="🟢";
    }

    //metodo para verificar si una celda es valida(esta dentro de la matriz)
    bool esCeldaValida(int x, int y, int tamanho){
        return (x < tamanho && y < tamanho && x>=0 && y>=0);
    }

    //metodo para obtener las posiciones cercanas (vecinas) de una posicion x
    pair<int, int> obtenerVecino(int x, int y, int direccion_x, int direccion_y, int paso){
        return {x + direccion_x*paso, y + direccion_y*paso};
    }

    //metodo para generar el laberinto
    void generarLaberinto(int x, int y){

        //creamos una lista de las direcciones posibles
        vector<pair<int, int>> direcciones_posibles = {{-1,0},{1,0},{0,1},{0,-1}};
        auto rng = default_random_engine(random_device{}());
        shuffle(direcciones_posibles.begin(), direcciones_posibles.end(), rng); //mezclamos aleatoriamente el vector

        for ( pair<int, int> direccion : direcciones_posibles){ //for para comprobar todas las direcciones y generar el laberinto recursivamente
            pair<int, int> nueva_x_y = obtenerVecino(x, y, direccion.first, direccion.second, 2); //obtenemos los vecinos a 2 celdas
            int nx = nueva_x_y.first; 
            int ny = nueva_x_y.second;

            //verificamos si la nueva celda es valida (dentro del tablero) y todavia no se visito
            if (esCeldaValida(nx, ny, tamanho) && matriz[nx][ny]=="🟥")
            {
                matriz[x][y]="  ";
                matriz[nx][ny] = "  ";
                matriz[(x+nx)/2][(y+ny)/2] = "  ";

                //llamada recursiva
                generarLaberinto(nx, ny);
            }            
        }        
    }

    //metodo para resolver el laberinto
    bool resolverDFS(int x, int y){
        //verificamos si la posicion es la salida, si es la salida la resolucion devuelve true
        if (matriz[x][y]=="🟢")//si la posicion es igual a la salida
        {
            return true;
        }

        //si no es la salida marcamos esa celda con un . que es parte del camino recorrido
        if (matriz[x][y] != "🟣"){ //si es distinto de la entrada, marcamos el camino recorrido
            matriz[x][y] = ". ";
        }

        vector<pair<int, int>> direcciones_posibles = {{-1,0},{1,0},{0,1},{0,-1}};

        //ahora avanzamos en las celdas vecinas laterales a la posicion en donde estamos
        for (pair<int, int> direccion : direcciones_posibles){
            pair<int, int> nueva_x_y = obtenerVecino(x, y, direccion.first, direccion.second, 1); //obtenemos los vecinos a 1 celda
            int nx = nueva_x_y.first; 
            int ny = nueva_x_y.second;

            //si la celda vecina es valida (dentro del tablero, y es parte del camino)
            if (esCeldaValida(nx, ny, tamanho) && (matriz[nx][ny]=="  " || matriz[nx][ny]=="🟢"))
            {
                // llamamos recursivamente a resolverDFS para que siga analizando las otras posiciones
                if (resolverDFS(nx, ny) == true){
                    return true;
                }
            }
        }
        //si en ninguna direccion podemos seguir avanzando, retrocedemos
        if (matriz[x][y] != "🟣"){
            matriz[x][y] = "  "; //solo desmarcamos si no es la entrada
        }

        return false;  
    }
        
public:
    //constructor
    Laberinto(int tamanho){
        this->tamanho = tamanho; //guardamos el tamanho
        inicializacionMatriz(); //crea la matriz y genera el laberinto
    }

    //metodos publicos y principales
    //metodo para resolver el laberinto
    void resolver(){
        if (resolverDFS(0,0))
        {
            cout << "Resolucion del laberinto" << endl;
        }
        else
        {
            cout << "El laberinto no tiene resolucion" << endl;
        }
    }
    void imprimir(){
        for (int i = 0; i < tamanho; i++)
        {
            for (int j = 0; j < tamanho; j++)
            {
                cout << matriz[i][j];
            }
            cout << endl;
        }
    }

};

//declaramos la funcion para validar enteros impares
int enteroImpar();

//funcion main
int main()
{
    cout << "Hola mundo" << endl;
    srand(time(0)); //semilla para aleatoriedad
    
    //pedimos al usuario el tamanho y lo validamos
    int tamanho;
    cout << "Ingrese el tamaño de la matriz cuadrada donde ira el laberinto(solo numeros impares del 9 al 31):";
    tamanho = enteroImpar();
    while (tamanho > 31 || tamanho < 9)
    {
        cout << "Por favor ingrese un numero PAR entre 9 y 31:";
        tamanho = enteroImpar();
    }
    
    //creamos el objeto laberinto pasandole el tamano
    Laberinto milaberinto(tamanho); //tamanho del laberinto

    cout << "Laberinto generado" << endl;
    milaberinto.imprimir();

    cout << "Resolviendo..." << endl;
    milaberinto.resolver();

    cout << "Laberinto resuelto:" << endl;
    milaberinto.imprimir();

    return 0;
}

//definimos la funcion 
int enteroImpar()
{
    int num;
    cin >> num;
    while (num==false)
    {
        cin.ignore();
        cout << "Ingrese un numero Impar:";
        cin >> num;
    }
    
    while (num%2==0)
    {
        cin.ignore();
        cout << "Porfavor ingrese un numero Impar:";
        cin >> num;
    }
    
    return num;
}

