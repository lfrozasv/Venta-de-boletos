#include <iostream>
#include <windows.h>  //Para colorear
#include <iomanip> //Controlar los decimales en los precios

using namespace std;

// --- Constantes y Variables Globales ---

const short MAX_FILAS = 30; //Tamaño de la sala
const short MAX_COLUMNAS = 25; 

// Usamos tu enumeración de colores para la API de Windows
enum Colores
{
    Blanco = 15,  // Color para etiquetas y texto estándar
    Gris = 8,     // Para 'X'
    Purpura = 13, // para Platinum
    Azul = 9,     // para VIP
    Verde = 2,    // para Senior
    Naranja = 6,   // para General
    Amarillo = 14   // para Total
};

const char color_total = 'E';

// Precios y Capacidad
 
const float PRECIO_PLATINUM = 200.0; //Asigna los precios como constantes
const float PRECIO_VIP = 150.0;
const float PRECIO_SENIOR = 100.0;
const float PRECIO_GENERAL = 50.0;

// Arreglo 2D para gestionar el estado de la sala
char sala[MAX_FILAS][MAX_COLUMNAS]; //Matrices que almacenan la info de la sala

// Arreglo 2D para guardar ventas de la sala
int ventas[MAX_FILAS][MAX_COLUMNAS]; //Matrices que almacenan la info de las ventas

// Variables para el reporte de ventas
float ingreso_platinum = 0, ingreso_vip = 0, ingreso_senior = 0, ingreso_general = 0;
int cantidad_platinum = 0, cantidad_vip = 0, cantidad_senior = 0, cantidad_general = 0;

// Variables para el historial
int correlativo_venta = 0;
char VENTA1_TIPO = ' ', VENTA2_TIPO = ' ';
float VENTA1_MONTO = 0, VENTA2_MONTO = 0;
int VENTA1_CANTIDAD = 0, VENTA2_CANTIDAD = 0;
int VENTA1_NUMERO = 0, VENTA2_NUMERO = 0;
int VENTA1_F1 = 0, VENTA1_A1 = 0, VENTA1_F2 = 0, VENTA1_A2 = 0, VENTA1_F3 = 0, VENTA1_A3 = 0, VENTA1_F4 = 0, VENTA1_A4 = 0, VENTA1_F5 = 0, VENTA1_A5 = 0;
int VENTA2_F1 = 0, VENTA2_A1 = 0, VENTA2_F2 = 0, VENTA2_A2 = 0, VENTA2_F3 = 0, VENTA2_A3 = 0, VENTA2_F4 = 0, VENTA2_A4 = 0, VENTA2_F5 = 0, VENTA2_A5 = 0;


// --- DECLARACIÓN DE FUNCIONES ---

void cambiar_color_texto(Colores color);
void imprimir_etiqueta(char prefijo, int numero);
void inicializar_sala(char matriz[][MAX_COLUMNAS], int matriz_ventas[][MAX_COLUMNAS]);
void imprimir_sala(char matriz[][MAX_COLUMNAS]);
void imprimir_sala2(int matriz_ventas[][MAX_COLUMNAS]);
void mostrar_menu();
char obtener_operacion();
bool operacion_es_valida(char op);
bool repetir_programa();
void comprar_boletos();
void imprimir_historial();
void reportar_ventas();
bool tipo_boleto_es_valido(char tipo);
int calcular_disponibles(char tipo);
bool cantidad_es_valida(int cantidad, int disponibles);
bool asiento_es_valido(char tipo, int fila, int asiento);
//nuevos
void imprimir_venta_historial();
int numero_mayor(int matriz_ventas[MAX_FILAS][MAX_COLUMNAS]);
void imprimir_detalle_boletos(int matriz_ventas[MAX_FILAS][MAX_COLUMNAS], char matriz[MAX_FILAS][MAX_COLUMNAS], int numero);
void imprimir_detalle_compra_exitosa(int matriz_ventas[MAX_FILAS][MAX_COLUMNAS], char matriz[MAX_FILAS][MAX_COLUMNAS], int numero, int cantidad);
void imprimir_resumen_boletos(int matriz_ventas[MAX_FILAS][MAX_COLUMNAS], char matriz[MAX_FILAS][MAX_COLUMNAS], int numero, char tipo_asiento);
char tipo_asiento_venta(int matriz_ventas[MAX_FILAS][MAX_COLUMNAS], char matriz[MAX_FILAS][MAX_COLUMNAS], int numero_venta);
void guardar_venta(char tipo_boleto, int fila, int asientom, int numero_venta);
void imprimir_compra(int cantidad, int numero_venta);
bool esNumerico(const char* texto);
// --- Función Principal ---

int main() {
    char operacion;
        bool continuar = true;

    inicializar_sala(sala, ventas);

    do { 
        imprimir_sala(sala); //Muestra la sala y el menu
        mostrar_menu();
        operacion = obtener_operacion();

        switch (operacion) { //Obtiene la opcion del usuario, usa switch para llamar a la funcion correspondiente
        case 'c':
        case 'C':
            comprar_boletos();
            break;
        case 'h': 
        case 'H':
            imprimir_historial();
            break;
        case 'v':
            imprimir_sala2(ventas);
            break;
        case 'r':
        case 'R':
            reportar_ventas();
            break;
        }
        continuar = repetir_programa();
    } while (continuar);

    
    cambiar_color_texto(Blanco);  //Cambia el color de la consola de vuelta a blanco antes de salir
    return 0;
}


// --- IMPLEMENTACIÓN DE FUNCIONES DE VISUALIZACIÓN ---

void cambiar_color_texto(Colores color) { 
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), (int)color); // Cambia el color del texto en la consola
}

void imprimir_etiqueta(char prefijo, int numero) { //Formatea las etiquetas para que siempre tengan 2 digitos 
    cout << prefijo;
    if (numero < 10) {
        cout << "0";
    }
    cout << numero;
}
void imprimir_sala2(int matriz[][MAX_COLUMNAS]) { //Recorre la matriz e imprime el estado de cada asiento
    cambiar_color_texto(Blanco);
    cout << "+========================================================================================================+\n";
    cout << "|                                       SISTEMA DE VENTAS DE BOLETOS                                     |\n";
    cout << "+========================================================================================================+\n";
    
    // cambiar_color_texto(Blanco); 
    // imprimie las A01-A25
    cout << "     "; // por que?
    for(int j = 0; j < MAX_COLUMNAS; j++) {
        imprimir_etiqueta('A', j + 1);
        cout << " "; 
    }
    // imprimie las A01-A25
    cout << "\n\n";

    for(int i = 0; i < MAX_FILAS; i++) {
        cambiar_color_texto(Blanco); 
        int f = i + 1;
        imprimir_etiqueta('F', f);
        cout << ": ";

        for(int j = 0; j < MAX_COLUMNAS; j++) {
            int asiento = matriz[i][j];

            cout << " " << asiento << "  "; // cambiado el espaciado
        }
        cout << endl;

        /* Genera saltos de linea
        if (i == 9 || i == 17 || i == 19) { 
            cout << endl;
        }
            */
    }
}
void imprimir_sala(char matriz[][MAX_COLUMNAS]) {
    cambiar_color_texto(Blanco);
    cout << "+========================================================================================================+\n";
    cout << "|                                       SISTEMA DE VENTAS DE BOLETOS                                     |\n";
    cout << "+========================================================================================================+\n";
    
    // cambiar_color_texto(Blanco); 
    // imprimie las A01-A25
    cout << "     "; // por que?
    for(int j = 0; j < MAX_COLUMNAS; j++) {
        imprimir_etiqueta('A', j + 1);
        cout << " "; 
    }
    // imprimie las A01-A25
    cout << "\n\n";

    for(int i = 0; i < MAX_FILAS; i++) {
        cambiar_color_texto(Blanco); 
        imprimir_etiqueta('F', i + 1);
        cout << ": ";

        for(int j = 0; j < MAX_COLUMNAS; j++) {
            char asiento = matriz[i][j];
            
            if (asiento == 'P') cambiar_color_texto(Purpura);
            else if (asiento == 'V') cambiar_color_texto(Azul);
            else if (asiento == 'S') cambiar_color_texto(Verde);
            else if (asiento == 'G') cambiar_color_texto(Naranja);
            else if (asiento == 'X') cambiar_color_texto(Gris);
            else cambiar_color_texto(Blanco);

            cout << " " << asiento << "  "; // cambiado el espaciado
        }
        cout << endl;

        /* Genera saltos de linea
        if (i == 9 || i == 17 || i == 19) { 
            cout << endl;
        }
            */
    }
    cambiar_color_texto(Blanco);
}



void inicializar_sala(char matriz[][MAX_COLUMNAS], int matriz_ventas[][MAX_COLUMNAS]) { //Prepara la sala de inicio, pone los pasillos y asientos ocupados
    for(int i = 0; i < MAX_FILAS; i++) {
        for(int j = 0; j < MAX_COLUMNAS; j++) {
            matriz[i][j] = 'X';
        }
    }
    for(int i = 10; i <= 11; i++) for(int j = 0; j < MAX_COLUMNAS; j++) matriz[i][j] = ' '; //Creando los pasillos
    for(int i = 18; i <= 19; i++) for(int j = 0; j < MAX_COLUMNAS; j++) matriz[i][j] = ' ';
    for(int i = 0; i < MAX_FILAS; i++) {
        if (matriz[i][8] != ' ') matriz[i][8] = ' '; 
        if (matriz[i][16] != ' ') matriz[i][16] = ' '; 
    }

    // rellenar asientos

    // matriz de asientos
    // matriz_ventas para ventas
    for (int j = 9; j <= 13; j++) {matriz[1][j] = 'P'; matriz_ventas[1][j] = 1;}  // llena F02: A10 al A14 ocupados
    for (int j = 1; j <= 2; j++) {matriz[14][j] = 'S'; matriz_ventas[14][j] = 2;}  // llena F15: A11-A14 ocupados
    for (int j = 18; j <= 20; j++) {matriz[3][j] = 'V'; matriz_ventas[3][j] = 3;}  // llena F05: A03 al A06 ocupados
    for (int j = 2; j <= 5; j++) {matriz[4][j] = 'V'; matriz_ventas[4][j] = 4;}  // llena F04: A19 al A21 ocupados
    for (int j = 11; j <= 12; j++) {matriz[21][j] = 'G'; matriz_ventas[21][j] = 5;}  // llena F22: A12-A13 ocupados
    for (int j = 12; j <= 15; j++) {matriz[7][j] = 'P'; matriz_ventas[7][j] = 6;}  // llena F05: A03 al A06 ocupados   
    for (int j = 10; j <= 12; j++) {matriz[15][j] = 'S'; matriz_ventas[15][j] = 7;}  // llena F16: A02-A03 ocupados
    for (int j = 0; j <= 1; j++) {matriz[23][j] = 'G'; matriz_ventas[23][j] = 8;}  // llena F24: A01-A02 ocupados
    for (int j = 0; j <= 2; j++) {matriz[22][j] = 'G'; matriz_ventas[22][j] = 8;}  // llena F23: A01-A03 ocupados
    for (int j = 19; j <= 21; j++) {matriz[21][j] = 'G'; matriz_ventas[21][j] = 9;}  // llena F22: A20-A22 ocupados
    for (int j = 18; j <= 21; j++) {matriz[13][j] = 'S'; matriz_ventas[13][j] = 10;}  // llena F14: A19-A22 ocupados

    cantidad_platinum = 9; ingreso_platinum = cantidad_platinum * PRECIO_PLATINUM;
    cantidad_vip = 7;      ingreso_vip = cantidad_vip * PRECIO_VIP;
    cantidad_senior = 9;   ingreso_senior = cantidad_senior * PRECIO_SENIOR;
    cantidad_general = 10;  ingreso_general = cantidad_general * PRECIO_GENERAL;
}


// --- IMPLEMENTACIÓN DE FUNCIONES DE LA APLICACIÓN ---

void mostrar_menu() {
    cambiar_color_texto(Blanco);
    cout << "\n+-----------------------------------------[Menu de Operaciones]-----------------------------------------+" << endl;
    cout << " " << endl;
    cout << " [C] Comprar boletos." << endl;
    cout << " [H] Historial de ventas." << endl;
    cout << " [R] Reporte de ventas." << endl;
    cout << " " << endl;
}

char obtener_operacion() {
    char op;
    bool es_valido = false;
    do {
        cout << "Ingrese la operacion: ";
        cin >> op;
        es_valido = operacion_es_valida(op); //Valida que la operacion este dentro de las opciones
        if (!es_valido) {
            cout << "La operacion debe estar dentro de las opciones validas [r, h, s] o [R, H, S]." << endl;
        }
    } while (!es_valido);
    return op;
}

// CAMBIO: Acepta mayúsculas y minúsculas
bool operacion_es_valida(char op) {
    return op == 'C' || op == 'c' || op == 'H' || op == 'h' || op == 'R' || op == 'r';
}

// CAMBIO: Acepta mayúsculas y minúsculas
bool repetir_programa() {
    char repetir_programa_char = '\0';
    do {
        cout << endl << endl;
        cout << "Quiere volver a realizar otra operacion? (S/N): ";
        cin >> repetir_programa_char;

        if(cin.fail()) {
            cin.clear();            
            cin.ignore(1000, '\n');
        }

        if(repetir_programa_char == 's' || repetir_programa_char == 'n')
            repetir_programa_char -= 32;
        
        if(repetir_programa_char != 'S' && repetir_programa_char != 'N')
            cout << "Opcion no valida." << endl;
 
        cout << endl;
        
        if(repetir_programa_char == 'S') {
            system("cls");
            return true;
        }     

    } while(repetir_programa_char != 'S' && repetir_programa_char != 'N');

return false; 
}


// CAMBIO: Acepta mayúsculas y minúsculas
bool tipo_boleto_es_valido(char tipo) {
    return tipo == 'P' || tipo == 'p' || tipo == 'V' || tipo == 'v' || 
           tipo == 'S' || tipo == 's' || tipo == 'G' || tipo == 'g';
}

int calcular_disponibles(char tipo) {
    if (tipo == 'P' || tipo == 'p') return 70 - cantidad_platinum;
    if (tipo == 'V' || tipo == 'v') return 160 - cantidad_vip;
    if (tipo == 'S' || tipo == 's') return 150 - cantidad_senior;
    if (tipo == 'G' || tipo == 'g') return 250 - cantidad_general;
    return 0;
}

bool cantidad_es_valida(int cantidad, int disponibles) {

    if (cantidad <= 0) {
        cout << "La cantidad debe ser un numero entero positivo." << endl;
        return false;
    }
    if (cantidad > disponibles) {
        cout << "La cantidad de boletos no puede ser mayor a los disponibles." << endl;
        return false;
    }
    if (cantidad > 5) {
        cout << "No se puede comprar mas de 5 boletos al mismo tiempo." << endl;
        return false;
    }
   return true;
}

bool asiento_es_valido(char tipo, int fila, int asiento) {
    if (fila <= 0 || fila > MAX_FILAS || asiento <= 0 || asiento > MAX_COLUMNAS) {
        cout << "Fila o asiento fuera del rango de la sala." << endl;
        return false;
    }
    if (sala[fila - 1][asiento - 1] == ' ') {
        cout << "No se puede asignar un asiento que se encuentra en los pasillos." << endl;
        return false;
    }
    if (sala[fila - 1][asiento - 1] != 'X') {
        cout << "No se puede asignar un asiento que se encuentra ocupado." << endl;
        return false;
    }

    // CAMBIO: Acepta mayúsculas y minúsculas
    if (tipo == 'P' || tipo == 'p') {
        if (fila >= 1 && fila <= 10 && asiento >= 10 && asiento <= 16) return true;
        cout << "Los boletos Platinum solo pueden ser asignados en: \n Filas: [F01-F10]. Asientos: [A10-A16]." << endl;
        return false;
    }
    if (tipo == 'V' || tipo == 'v') {
        if (fila >= 1 && fila <= 10 && ((asiento >= 1 && asiento <= 8) || (asiento >= 18 && asiento <= 25))) return true;
        cout << "Los boletos VIP solo pueden ser asignados en el rango: Filas: [F01-F10]. Asientos: [A01-A08], [A18-A25]." << endl;
        return false;
    }
    if (tipo == 'S' || tipo == 's') {
        if (fila >= 13 && fila <= 18 && asiento >= 1 && asiento <= 25) return true;
        cout << "Los boletos Senior solo pueden ser asignados en el rango: Filas: [F13-F18]. Asientos: [A01-A25]." << endl;
        return false;
    }
    if (tipo == 'G' || tipo == 'g') {
        if (fila >= 21 && fila <= 30 && asiento >= 1 && asiento <= 25) return true;
        cout << "Los boletos General solo pueden ser asignados en el rango: Filas: [F21-F30]." << endl;
        return false;
    }
    return false;
}

void comprar_boletos() { //Gestiona todo el proceso de compra 
    char tipo_boleto; 
    char entrada[100];
    char entrada_fila[100];
    char entrada_asiento[100];
    int cantidad = 0, disponibles = 0;
    float monto_por_boleto = 0, monto_total = 0;
    bool valido = false;
    Colores color_boleto = Blanco;
    string nombre_boleto = "";

    cout << "\n+--------------------------------------------[Comprar Boleto]--------------------------------------------+" << endl;
    cout << " " << endl;
    do {
    cout << "Tipos de Boleto:"; //Pide y valida el tipo de boleto 
    cambiar_color_texto(Blanco);
    cout << "[P]=Platinum";
    cambiar_color_texto(Blanco);
    cout << ", ";
    cambiar_color_texto(Azul);
    cout << "[V]=VIP";
    cambiar_color_texto(Blanco);
    cout << ", ";
    cambiar_color_texto(Verde);
    cout << "[S]=Senior";
    cambiar_color_texto(Blanco);
    cout << ", ";
    cambiar_color_texto(Naranja);
    cout << "[G]=General";
    cambiar_color_texto(Blanco);
    cout << endl;

    cout << "Ingrese el tipo: ";
    cin >> tipo_boleto;

    valido = tipo_boleto_es_valido(tipo_boleto);

    if (!valido) {
        cout << "El tipo de boleto debe de ser un caracter [g, s, v, p] o [G, S, V, P]." << endl;
    } else {
        cout << endl;   
    }
} while (!valido);


    
    // CAMBIO: Acepta mayúsculas y minúsculas para definir el color y nombre
    if (tipo_boleto == 'P' || tipo_boleto == 'p') { color_boleto = Purpura; nombre_boleto = "Platinum"; tipo_boleto = 'P';}
    if (tipo_boleto == 'V' || tipo_boleto == 'v') { color_boleto = Azul;    nombre_boleto = "VIP"; tipo_boleto = 'V';}
    if (tipo_boleto == 'S' || tipo_boleto == 's') { color_boleto = Verde;   nombre_boleto = "Senior"; tipo_boleto = 'S';}
    if (tipo_boleto == 'G' || tipo_boleto == 'g') { color_boleto = Naranja;  nombre_boleto = "General"; tipo_boleto = 'G';}

    disponibles = calcular_disponibles(tipo_boleto);
        
    valido = false;
    do {
        cambiar_color_texto(color_boleto);
        cout << "[Boletos " << nombre_boleto << " disponibles = " << disponibles << "]" << endl;
        cambiar_color_texto(Blanco);
        cout << "Ingrese la cantidad de boletos: ";
        cin >> entrada;
        if(!esNumerico(entrada) ){
            cout << "La cantidad debe de ser un numero entero positivo.\n";
        }else{
            cantidad = atoi(entrada);
            valido = cantidad_es_valida(cantidad, disponibles);
        }
    } while (!valido);

    
    int i = 1;
    int ultima_venta = numero_mayor(ventas);
    do {
        valido = false;
        do {
            int fila_temp, asiento_temp;
            cambiar_color_texto(color_boleto);
            cout << "[Boleto " << nombre_boleto << " " << i << "] ";
            cambiar_color_texto(Blanco);
            cout << "Ingrese [F]ila y [A]siento: ";
            cin >> entrada_fila >> entrada_asiento;
            if(!esNumerico(entrada_fila) || !esNumerico(entrada_asiento) ){
                cout << "La fila y el asiento deben ser numeros enteros positivos.\n";
            }else{
                fila_temp = atoi(entrada_fila);
                asiento_temp = atoi(entrada_asiento);
                valido = asiento_es_valido(tipo_boleto, fila_temp, asiento_temp);
                if(valido){
                    guardar_venta(tipo_boleto, (fila_temp-1), (asiento_temp-1), ultima_venta);
                }
            }
        } while(!valido);
        i = i + 1;
    } while (i <= cantidad);


    
    if (tipo_boleto == 'P') { monto_por_boleto = PRECIO_PLATINUM; cantidad_platinum += cantidad; ingreso_platinum += monto_por_boleto * cantidad; }
    if (tipo_boleto == 'V') { monto_por_boleto = PRECIO_VIP; cantidad_vip += cantidad; ingreso_vip += monto_por_boleto * cantidad; }
    if (tipo_boleto == 'S') { monto_por_boleto = PRECIO_SENIOR; cantidad_senior += cantidad; ingreso_senior += monto_por_boleto * cantidad; }
    if (tipo_boleto == 'G') { monto_por_boleto = PRECIO_GENERAL; cantidad_general += cantidad; ingreso_general += monto_por_boleto * cantidad; }
    
    monto_total = monto_por_boleto * cantidad;
    imprimir_compra(cantidad, ultima_venta);
}

// valida que es numerica la entrara en cin 
bool esNumerico(const char* texto) {
    int i = 0;
    if (texto[0] == '\0') return false; // vacío

    do {
        if (texto[i] < '0' || texto[i] > '9') {
            return false; // si encuentra algo que no sea número
        }
        i++;
    } while (texto[i] != '\0');

    return true;

}

void imprimir_compra(int cantidad, int numero_venta){
    char tipo_asiento = tipo_asiento_venta(ventas, sala, numero_venta+1);
    Colores color_boleto = Blanco;
    string nombre_boleto = "";
    if (tipo_asiento == 'P') { color_boleto = Purpura; nombre_boleto = "Platinum"; }
    if (tipo_asiento == 'V') { color_boleto = Azul;    nombre_boleto = "VIP"; }
    if (tipo_asiento == 'S') { color_boleto = Verde;   nombre_boleto = "Senior"; }
    if (tipo_asiento == 'G') { color_boleto = Naranja;  nombre_boleto = "General"; }

    cout << " " << endl;
    cout << "+---------------------------------+" << endl;
    cout << "|         Compra Exitosa          |" << endl;
    cout << "+---------------------------------+" << endl;
    cout << "  Cantidad de boletos: " << cantidad << endl;
    cout << "  Tipo de boleto:     ";
    cambiar_color_texto(color_boleto);
    cout << nombre_boleto << endl;
    cambiar_color_texto(Blanco);
    cout << "  Asientos asignados: ";
    
    cambiar_color_texto(color_boleto);
    imprimir_detalle_compra_exitosa(ventas, sala, numero_venta+1, cantidad);
    cambiar_color_texto(Blanco);
    
    cout << "\n+---------------------------------+" << endl;
}



void guardar_venta(char tipo_boleto, int fila, int asiento, int numero_venta){
    sala[fila][asiento] = tipo_boleto;
    ventas[fila][asiento] = numero_venta+1;
}

void imprimir_historial() {
    cout << "\n+-------------------------------------------[Historial Ventas]-------------------------------------------+" << endl;
    cout << " " << endl;
    imprimir_venta_historial();
    cout << " " << endl; 
    cout << "+--------------------------------------------------------------------------------------------------------+" << endl;
}




void reportar_ventas() {
    float total_ingreso = ingreso_platinum + ingreso_vip + ingreso_senior + ingreso_general;
    int total_cantidad = cantidad_platinum + cantidad_vip + cantidad_senior + cantidad_general;
    
    float ocupacion_p = (70 > 0) ? (float(cantidad_platinum) / 70) * 100 : 0;
    float ocupacion_v = (160 > 0) ? (float(cantidad_vip) / 160) * 100 : 0;
    float ocupacion_s = (150 > 0) ? (float(cantidad_senior) / 150) * 100 : 0;
    float ocupacion_g = (250 > 0) ? (float(cantidad_general) / 250) * 100 : 0;
    
    int capacidad_total = 70 + 160 + 150 + 250;
    float ocupacion_total = (capacidad_total > 0) ? (float(total_cantidad) / capacidad_total) * 100 : 0;

    cout << "\n+-------------------------------------------[Reporte de Ventas]------------------------------------------+" << endl;
    cout << "\n";
    cout << " Tipo Boleto | Ingreso (S/) | Cantidad | Ocupacion |" << endl;
    cout << "\n";
    
    cambiar_color_texto(Purpura); cout << "  Platinum:  "; cambiar_color_texto(Blanco); 
    // Usamos printf para formatear la línea
    printf("| %12.2f | %8d | %8.2f %% |\n", ingreso_platinum, cantidad_platinum, ocupacion_p);

    cambiar_color_texto(Azul); cout << "  VIP:       "; cambiar_color_texto(Blanco); 
    printf("| %12.2f | %8d | %8.2f %% |\n", ingreso_vip, cantidad_vip, ocupacion_v);

    cambiar_color_texto(Verde); cout << "  Senior:    "; cambiar_color_texto(Blanco); 
    printf("| %12.2f | %8d | %8.2f %% |\n", ingreso_senior, cantidad_senior, ocupacion_s);

    cambiar_color_texto(Naranja); cout << "  General:   "; cambiar_color_texto(Blanco); 
    printf("| %12.2f | %8d | %8.2f %% |\n", ingreso_general, cantidad_general, ocupacion_g);
    
    cout << "\n";
    cambiar_color_texto(Amarillo); cout << "  Total:     "; cambiar_color_texto(Blanco); 
    printf("| %12.2f | %8d | %8.2f %% |\n", total_ingreso, total_cantidad, ocupacion_total);
    
    cout << "+--------------------------------------------------------------------------------------------------------+" << endl;
}


void imprimir_venta_historial(){ //Funcion que no recibe parametros y no devuelve nada
    // recorrer matriz para encontrar la ultima venta
    int ultima_venta = numero_mayor(ventas); // buscar ultima numero de venta guardado en matriz ventas
    //cout << tipo_asiento_venta(ventas, sala, 8);
    //imprimir_detalle_boletos(ventas, sala, 8);
    for (int i = 0; i < ultima_venta; i++){
        char tipo_asiento = tipo_asiento_venta(ventas, sala, i+1);
        imprimir_resumen_boletos(ventas, sala, i+1, tipo_asiento);
        imprimir_detalle_boletos(ventas, sala, i+1);
        cout << "\n";
    }
}   

int numero_mayor(int matriz[MAX_FILAS][MAX_COLUMNAS]){
    int mayor = 0;
    for (int i = 0; i < MAX_FILAS; i++) {
        for (int j = 0; j < MAX_COLUMNAS; j++) {
            if (matriz[i][j] > mayor) {
                mayor = matriz[i][j];
            }
        }
    }
    return mayor;
}

// evaluar en matriz sala que letra corresponde al numero_venta
char tipo_asiento_venta(int matriz_ventas[MAX_FILAS][MAX_COLUMNAS], char matriz[MAX_FILAS][MAX_COLUMNAS], int numero){
    int f = 0;
    int a = 0;  
    for (int i = 0; i  < MAX_FILAS; i++) {
        for (int j = 0; j  < MAX_COLUMNAS; j++) {
            if (matriz_ventas[i][j] == numero) {
                return matriz[i][j]; 
            }
        }
    }
    return ' '; // si no se encontró nada
}

void imprimir_detalle_boletos(int matriz_ventas[MAX_FILAS][MAX_COLUMNAS], char matriz[MAX_FILAS][MAX_COLUMNAS], int numero){
    for (int i = MAX_FILAS-1; i >= 0; i--) {
        for (int j = 0; j  < MAX_COLUMNAS; j++) {
            if (matriz_ventas[i][j] == numero) {
                int f = i+1;// 1+1
                int a = j+1; // 9+1
                cambiar_color_texto(Amarillo);
                if(f < 10 && f > 0 ) {
                    if(a < 10 && a > 0 ) {
                        cout << "F0" << f << "-A0" << a << " ";
                    }else{
                        cout << "F0" << f << "-A" << a << " ";
                    } 
                } 
                 
                if(f < 100 && f >= 10 ) {
                    if(a < 10 && a > 0 ) {
                        cout << "F" << f << "-A0" << a << " ";
                    }else{
                        cout << "F" << f << "-A" << a << " ";
                    } 
                }                   
            }
        }
    }
    cambiar_color_texto(Blanco);
}

void imprimir_detalle_compra_exitosa(int matriz_ventas[MAX_FILAS][MAX_COLUMNAS], char matriz[MAX_FILAS][MAX_COLUMNAS], int numero, int cantidad){
    int filas_restantes = cantidad;
    for (int i = MAX_FILAS-1; i >= 0; i--) {
        for (int j = 0; j  < MAX_COLUMNAS; j++) {
            if (matriz_ventas[i][j] == numero) {
                char asiento = matriz[i][j];
                int f = i+1;
                int a = j+1;
                cambiar_color_texto(Amarillo);
                if(f < 10 && f > 0 ) {
                    if(a < 10 && a > 0 ) {
                        cout << "F0" << f << "-A0" << a << " ";
                    }else{
                        cout << "F0" << f << "-A" << a << " ";
                    } 
                } 
                 
                if(f < 100 && f >= 10 ) {
                    if(a < 10 && a > 0 ) {
                        cout << "F" << f << "-A0" << a << " ";
                    }else{
                        cout << "F" << f << "-A" << a << " ";
                    } 
                }
                if(filas_restantes > 1) cout << "\n" << "                      ";
                filas_restantes--;
            }
        }
    }
    cambiar_color_texto(Blanco);
}

void imprimir_resumen_boletos(int matriz_ventas[MAX_FILAS][MAX_COLUMNAS], char matriz[MAX_FILAS][MAX_COLUMNAS], int numero, char tipo_asiento){
    int contador = 0;
    int precio = 1;
    char color = Blanco;

    for (int i = 0; i  < MAX_FILAS; i++) {
        for (int j = 0; j  < MAX_COLUMNAS; j++) {
            if (matriz_ventas[i][j] == numero) {
                contador++;
            }
        }
    }
    cout << "- ";
    if (tipo_asiento == 'P') {precio = PRECIO_PLATINUM; cambiar_color_texto(Purpura);}
    if (tipo_asiento == 'V') { precio = PRECIO_VIP; cambiar_color_texto(Azul);};
    if (tipo_asiento == 'S') { precio = PRECIO_SENIOR; cambiar_color_texto(Verde);};
    if (tipo_asiento == 'G') { precio = PRECIO_GENERAL; cambiar_color_texto(Naranja); };

    if(numero < 10 && numero > 0 ) cout << tipo_asiento << "000" << numero; // de 1 a 9
    if(numero < 100 && numero >= 10 ) cout << tipo_asiento << "00" << numero; // de 10 a 99
    if(numero < 1000 && numero >= 100 ) cout<< tipo_asiento << "0" << numero; // de 100 a 999
    float total_boletos = precio*contador;
    cambiar_color_texto(Blanco);
    cout << " - " << "S/";
    cout << fixed << setprecision(2);
    cout << total_boletos; 
    if(total_boletos < 100 && total_boletos >= 10 ) cout << "       " <<  contador << " boletos: ";
    if(total_boletos < 1000 && total_boletos >= 100 ) cout << "      " <<  contador << " boletos: ";
    if(total_boletos < 10000 && total_boletos >= 1000 ) cout << "     " <<  contador << " boletos: ";
}

