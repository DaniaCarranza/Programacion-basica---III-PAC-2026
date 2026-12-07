
//Dania Maricela Carranza Salgado
//20181007873

#include <iostream> // Entrada y salida de datos (cin y cout)
#include <string>   // Manejo de cadenas de texto
#include <iomanip>  // Formato de tablas y numeros decimales
#include <cctype>   // Validacion y conversion de caracteres
#include <vector>   // Arreglos dinamicos
#include <ctime>    // Fecha del sistema
#include <sstream>  // Texto con formato (estadisticas)
#include <fstream>  // Creacion de archivos TXT
#include <cmath>    // Redondeo de valores
#include <cstdlib>  // exit

using namespace std;

// ==================================================
// PROGRAMA #4 - JOYERIA Y ACCESORIOS "PUMA LUX TIME"
// ==================================================

const int NUM_PROD = 12;
const int NUM_CAT = 5;
const int MAX_CLIENTES = 100;
const double ISV = 0.15;
const double TASA_USD = 26.42;
// El enunciado no indica el porcentaje de recargo de la tarjeta.
// Se asume 5% .
const double RECARGO_TARJETA = 0.05;

// --- VECTORES DE PRODUCTOS ---
int prodCodigos[NUM_PROD] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};
// Indice de categoria: 0 Relojes, 1 Cadenas, 2 Pulseras, 3 Sets, 4 Accesorios
int prodCat[NUM_PROD] = {0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 4};
string categorias[NUM_CAT] = {"Relojes", "Cadenas", "Pulseras", "Sets", "Accesorios"};
string prodNombres[NUM_PROD] = {
    "Puma Classic", "Puma Sport", "Puma Smart X",
    "Cadena acero delgada", "Cadena acero gruesa", "Cadena bano oro",
    "Pulsera cuero", "Pulsera acero", "Pulsera bano oro",
    "Set cadena + pulsera acero", "Set cadena + pulsera bano oro",
    "Aretes (par)"};
double prodPrecios[NUM_PROD] = {1450, 1900, 3600, 780, 1150, 1650, 420, 650, 980, 1350, 2200, 350};
int prodStock[NUM_PROD] = {12, 10, 8, 18, 12, 10, 22, 20, 14, 10, 8, 30};
int prodPuntos[NUM_PROD] = {80, 95, 140, 55, 75, 90, 25, 35, 60, 110, 160, 20};

// --- MATRIZ DE VENTAS: [producto][0 unidades, 1 ingreso neto, 2 descuento] ---
double ventas[NUM_PROD][3];
double gananciaCat[NUM_CAT];

// --- VECTORES DE CLIENTES ---
string cliNombres[MAX_CLIENTES];
int cliEdades[MAX_CLIENTES];
char cliSexos[MAX_CLIENTES];
int cliTipos[MAX_CLIENTES]; // 1 Regular, 2 VIP, 3 Mayorista
int cliPuntos[MAX_CLIENTES];
int totalClientes = 0;

// --- CARRITO ACTUAL ---
int carritoCant[NUM_PROD];

// --- ACUMULADORES DEL DIA ---
double totalDescuentos = 0, totalISV = 0, totalVendido = 0;
double totalRecargos = 0, totalDescFinancieros = 0;
int totalPuntosGenerados = 0, totalPuntosCanjeados = 0;
int conteoPago[3] = {0, 0, 0};
int numeroFactura = 1;

// ==================================================
// FUNCIONES DE VALIDACION Y ENTRADA
// ==================================================
bool esNombreValido(const string &t)
{
    bool tieneLetra = false;
    for (size_t i = 0; i < t.length(); i++)
    {
        unsigned char c = static_cast<unsigned char>(t[i]);
        if (isalpha(c))
            tieneLetra = true;
        else if (c != ' ')
            return false;
    }
    return tieneLetra;
}

bool esEnteroValido(const string &t, int &n)
{
    if (t.empty() || t.length() > 9)
        return false;
    for (size_t i = 0; i < t.length(); i++)
        if (!isdigit(static_cast<unsigned char>(t[i])))
            return false;
    n = stoi(t);
    return true;
}

// Monto numerico, no negativo y con maximo dos decimales
bool esMontoValido(const string &t, double &m)
{
    if (t.empty() || t.length() > 12)
        return false;
    bool punto = false, digito = false;
    int decimales = 0;
    for (size_t i = 0; i < t.length(); i++)
    {
        unsigned char c = static_cast<unsigned char>(t[i]);
        if (isdigit(c))
        {
            digito = true;
            if (punto)
                decimales++;
        }
        else if (c == '.' && !punto)
            punto = true;
        else
            return false;
    }
    if (!digito || decimales > 2)
        return false;
    m = stod(t);
    return true;
}

double redondear(double v)
{
    return round(v * 100.0) / 100.0;
}

int leerEntero(const string &msg, int minimo, int maximo)
{
    string entrada;
    int n;
    while (true)
    {
        cout << msg;
        if (!getline(cin, entrada)) exit(0);
        if (!esEnteroValido(entrada, n))
            cout << "FORMATO INVALIDO\n";
        else if (n < minimo || n > maximo)
            cout << "VALOR FUERA DE RANGO (" << minimo << " a " << maximo << ")\n";
        else
            return n;
    }
}

double leerMonto(const string &msg)
{
    string entrada;
    double m;
    while (true)
    {
        cout << msg;
        if (!getline(cin, entrada)) exit(0);
        if (esMontoValido(entrada, m))
            return m;
        cout << "MONTO INVALIDO (numero positivo, maximo 2 decimales)\n";
    }
}

char leerSN(const string &msg)
{
    string entrada;
    while (true)
    {
        cout << msg;
        if (!getline(cin, entrada)) exit(0);
        if (entrada.length() == 1 && (toupper(entrada[0]) == 'S' || toupper(entrada[0]) == 'N'))
            return static_cast<char>(toupper(entrada[0]));
        cout << "Ingrese S o N\n";
    }
}

string leerTextoNoVacio(const string &msg)
{
    string t;
    while (true)
    {
        cout << msg;
        if (!getline(cin, t)) exit(0);
        if (!t.empty())
            return t;
        cout << "El dato no puede estar vacio\n";
    }
}

// Limpia la consola (Windows o Linux/Mac)
void limpiarPantalla()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Detiene el programa hasta que el usuario presione Enter
void pausarPantalla()
{
    cout << "\nPresione Enter para continuar...";
    string basura;
    getline(cin, basura);
}

string obtenerFecha()
{
    time_t ahora = time(0);
    tm *f = localtime(&ahora);
    char buf[30];
    strftime(buf, sizeof(buf), "%d/%m/%Y", f);
    return string(buf);
}

string nombreTipo(int t)
{
    if (t == 1)
        return "Regular";
    if (t == 2)
        return "VIP";
    return "Mayorista";
}

// ==================================================
// INVENTARIO
// ==================================================

// Busqueda lineal del codigo en el vector de codigos
int buscarProducto(int codigo)
{
    for (int i = 0; i < NUM_PROD; i++)
        if (prodCodigos[i] == codigo)
            return i;
    return -1;
}

void mostrarInventario()
{
    cout << "\n=========================== INVENTARIO ===========================\n";
    cout << left << setw(7) << "Cod" << setw(12) << "Categoria" << setw(32) << "Producto"
         << right << setw(9) << "Precio" << setw(7) << "Inv." << setw(7) << "Pts" << "\n";
    cout << "------------------------------------------------------------------\n";
    for (int i = 0; i < NUM_PROD; i++)
    {
        cout << left << setw(7) << prodCodigos[i] << setw(12) << categorias[prodCat[i]]
             << setw(32) << prodNombres[i] << right << setw(9) << fixed << setprecision(2)
             << prodPrecios[i] << setw(7) << prodStock[i] << setw(7) << prodPuntos[i];
        if (prodStock[i] == 0)
            cout << "  AGOTADO";
        cout << "\n";
    }
}

// ==================================================
// CLIENTES
// ==================================================
int registrarCliente()
{
    if (totalClientes >= MAX_CLIENTES)
    {
        cout << "\nLimite de clientes alcanzado.\n";
        return -1;
    }
    string nombre;
    while (true)
    {
        cout << "\nNombre completo del cliente: ";
        if (!getline(cin, nombre)) exit(0);
        if (esNombreValido(nombre))
            break;
        cout << "FORMATO INVALIDO (solo letras)\n";
    }
    int edad = leerEntero("Edad del cliente (1 a 100): ", 1, 100);
    char sexo;
    while (true)
    {
        string s;
        cout << "Sexo (F/M): ";
        if (!getline(cin, s)) exit(0);
        if (s.length() == 1 && (toupper(s[0]) == 'F' || toupper(s[0]) == 'M'))
        {
            sexo = static_cast<char>(toupper(s[0]));
            break;
        }
        cout << "Ingrese F o M\n";
    }
    cout << "\nTipo de cliente:\n";
    cout << "1. Regular   (5% en Pulseras)\n";
    cout << "2. VIP       (10% en Relojes)\n";
    cout << "3. Mayorista (12% en Cadenas y Sets)\n";
    int tipo = leerEntero("Seleccione el tipo (1-3): ", 1, 3);

    int pos = totalClientes;
    cliNombres[pos] = nombre;
    cliEdades[pos] = edad;
    cliSexos[pos] = sexo;
    cliTipos[pos] = tipo;
    cliPuntos[pos] = 0;
    totalClientes++;
    cout << "\nCliente registrado: " << nombre << " (" << nombreTipo(tipo) << ")\n";
    return pos;
}

void mostrarClientes()
{
    if (totalClientes == 0)
    {
        cout << "\nNo hay clientes registrados.\n";
        return;
    }
    cout << "\n================== CLIENTES ==================\n";
    cout << left << setw(5) << "ID" << setw(26) << "Nombre" << setw(6) << "Edad"
         << setw(6) << "Sexo" << setw(11) << "Tipo" << "Puntos\n";
    for (int i = 0; i < totalClientes; i++)
    {
        cout << left << setw(5) << (i + 1) << setw(26) << cliNombres[i] << setw(6) << cliEdades[i]
             << setw(6) << cliSexos[i] << setw(11) << nombreTipo(cliTipos[i]) << cliPuntos[i] << "\n";
    }
}

void menuClientes()
{
    while (true)
    {
        cout << "\n========== MODULO DE CLIENTES ==========\n";
        cout << "1. Registrar cliente\n";
        cout << "2. Mostrar clientes\n";
        cout << "3. Regresar al menu principal\n";
        int op = leerEntero("Seleccione una opcion: ", 1, 3);
        if (op == 1)
            registrarCliente();
        else if (op == 2)
            mostrarClientes();
        else
            return;
    }
}

// Devuelve la posicion del cliente que realizara la compra (-1 si cancela)
int seleccionarCliente()
{
    if (totalClientes == 0)
    {
        cout << "\nDebe registrar un cliente para comprar.\n";
        return registrarCliente();
    }
    mostrarClientes();
    cout << "0. Registrar un cliente nuevo\n";
    int id = leerEntero("Ingrese el ID del cliente: ", 0, totalClientes);
    if (id == 0)
        return registrarCliente();
    return id - 1;
}

// ==================================================
// CARRITO
// ==================================================
bool carritoVacio()
{
    for (int i = 0; i < NUM_PROD; i++)
        if (carritoCant[i] > 0)
            return false;
    return true;
}

double subtotalCarrito()
{
    double s = 0;
    for (int i = 0; i < NUM_PROD; i++)
        s += carritoCant[i] * prodPrecios[i];
    return s;
}

int puntosCarrito()
{
    int p = 0;
    for (int i = 0; i < NUM_PROD; i++)
        p += carritoCant[i] * prodPuntos[i];
    return p;
}

int categoriasDistintas()
{
    bool hay[NUM_CAT] = {false, false, false, false, false};
    int n = 0;
    for (int i = 0; i < NUM_PROD; i++)
        if (carritoCant[i] > 0 && !hay[prodCat[i]])
        {
            hay[prodCat[i]] = true;
            n++;
        }
    return n;
}

// Regresa las unidades del carrito al inventario y lo vacia
void vaciarCarritoAInventario()
{
    for (int i = 0; i < NUM_PROD; i++)
    {
        prodStock[i] += carritoCant[i];
        carritoCant[i] = 0;
    }
}

void agregarAlCarrito()
{
    while (true)
    {
        mostrarInventario();
        int cod = leerEntero("\nCodigo del producto (0 para regresar): ", 0, 9999);
        if (cod == 0)
            return;
        int pos = buscarProducto(cod);
        if (pos == -1)
        {
            cout << "Codigo no valido.\n";
            continue;
        }
        if (prodStock[pos] == 0)
        {
            cout << "Producto agotado.\n";
            continue;
        }
        int cant = leerEntero("Cantidad: ", 1, 1000);
        if (cant > prodStock[pos])
        {
            cout << "Stock insuficiente (disponible: " << prodStock[pos] << ").\n";
            continue;
        }
        // Descuenta automaticamente la cantidad vendida del inventario
        prodStock[pos] -= cant;
        carritoCant[pos] += cant;
        cout << cant << " x " << prodNombres[pos] << " agregado al carrito.\n";
        if (prodStock[pos] == 0)
            cout << "Producto agotado.\n";
        if (leerSN("Desea agregar otro producto? (S/N): ") == 'N')
            return;
    }
}

void eliminarDelCarrito()
{
    if (carritoVacio())
    {
        cout << "\nEl carrito esta vacio.\n";
        return;
    }
    cout << "\n--- Productos en el carrito ---\n";
    for (int i = 0; i < NUM_PROD; i++)
        if (carritoCant[i] > 0)
            cout << prodCodigos[i] << ". " << prodNombres[i] << " x" << carritoCant[i] << "\n";
    int cod = leerEntero("Codigo a eliminar (0 para regresar): ", 0, 9999);
    if (cod == 0)
        return;
    int pos = buscarProducto(cod);
    if (pos == -1 || carritoCant[pos] == 0)
    {
        cout << "Ese producto no esta en el carrito.\n";
        return;
    }
    int cant = leerEntero("Cantidad a eliminar: ", 1, 1000);
    if (cant > carritoCant[pos])
    {
        cout << "No puede eliminar mas de lo que hay en el carrito.\n";
        return;
    }
    carritoCant[pos] -= cant;
    prodStock[pos] += cant; // Devuelve las unidades al inventario
    cout << "Producto eliminado del carrito.\n";
}

// ==================================================
// DESCUENTOS Y PROMOCIONES
// ==================================================
void registrarDescuento(vector<string> &nombres, vector<double> &montos,
                        const string &nombre, double monto)
{
    if (monto > 0)
    {
        nombres.push_back(nombre);
        montos.push_back(monto);
    }
}

// Reparte un descuento general entre los productos segun su peso en el subtotal
void repartir(double monto, double subtotal, double descLinea[])
{
    for (int i = 0; i < NUM_PROD; i++)
        descLinea[i] += monto * (carritoCant[i] * prodPrecios[i]) / subtotal;
}

// Calcula todos los descuentos acumulables y promociones.
// Llena descLinea[] (descuento por producto) y la lista de detalle.
double calcularDescuentos(int cli, double subtotal, double descLinea[],
                          vector<string> &nombres, vector<double> &montos)
{
    for (int i = 0; i < NUM_PROD; i++)
        descLinea[i] = 0;

    double dTipo = 0, dSexo = 0, dVol = 0, dSet = 0;
    for (int i = 0; i < NUM_PROD; i++)
    {
        if (carritoCant[i] == 0)
            continue;
        double linea = carritoCant[i] * prodPrecios[i];
        int cat = prodCat[i];
        double d = 0;

        // Descuento por tipo de cliente
        if (cliTipos[cli] == 1 && cat == 2)
            d += linea * 0.05;
        else if (cliTipos[cli] == 2 && cat == 0)
            d += linea * 0.10;
        else if (cliTipos[cli] == 3 && (cat == 1 || cat == 3))
            d += linea * 0.12;
        dTipo += d;
        descLinea[i] += d;

        // Descuento por genero
        d = 0;
        if (cliSexos[cli] == 'F' && cat == 2)
            d = linea * 0.08;
        else if (cliSexos[cli] == 'M' && cat == 0)
            d = linea * 0.05;
        dSexo += d;
        descLinea[i] += d;

        // Set Premium: cualquier set 5%
        if (cat == 3)
        {
            d = linea * 0.05;
            dSet += d;
            descLinea[i] += d;
        }

        // Por volumen: mas de 2 unidades del mismo producto 4%
        if (carritoCant[i] > 2)
        {
            d = linea * 0.04;
            dVol += d;
            descLinea[i] += d;
        }
    }
    registrarDescuento(nombres, montos, "Descuento por tipo de cliente (" + nombreTipo(cliTipos[cli]) + ")", dTipo);
    registrarDescuento(nombres, montos, cliSexos[cli] == 'F' ? "Descuento mujeres 8% en Pulseras" : "Descuento hombres 5% en Relojes", dSexo);
    registrarDescuento(nombres, montos, "Promo Set Premium 5%", dSet);
    registrarDescuento(nombres, montos, "Promo por volumen 4%", dVol);

    // Combo Elegante: Puma Classic (indice 0) + Cadena acero delgada (indice 3) -> 6%
    int n = min(carritoCant[0], carritoCant[3]);
    if (n > 0)
    {
        descLinea[0] += n * prodPrecios[0] * 0.06;
        descLinea[3] += n * prodPrecios[3] * 0.06;
        registrarDescuento(nombres, montos, "Promo Combo Elegante 6%", n * (prodPrecios[0] + prodPrecios[3]) * 0.06);
    }

    // Combo Fashion: Pulsera bano oro (indice 8) + Aretes (indice 11) -> 5%
    n = min(carritoCant[8], carritoCant[11]);
    if (n > 0)
    {
        descLinea[8] += n * prodPrecios[8] * 0.05;
        descLinea[11] += n * prodPrecios[11] * 0.05;
        registrarDescuento(nombres, montos, "Promo Combo Fashion 5%", n * (prodPrecios[8] + prodPrecios[11]) * 0.05);
    }

    // Compra mayor: L.5,000 -> 4%, L.2,500 -> 2%
    double dMayor = 0;
    if (subtotal >= 5000)
        dMayor = subtotal * 0.04;
    else if (subtotal >= 2500)
        dMayor = subtotal * 0.02;
    if (dMayor > 0)
    {
        repartir(dMayor, subtotal, descLinea);
        registrarDescuento(nombres, montos, subtotal >= 5000 ? "Compra mayor (L.5,000) 4%" : "Compra mayor (L.2,500) 2%", dMayor);
    }

    // 3 o mas categorias distintas -> 3% adicional
    if (categoriasDistintas() >= 3)
    {
        double d3 = subtotal * 0.03;
        repartir(d3, subtotal, descLinea);
        registrarDescuento(nombres, montos, "3 o mas categorias 3%", d3);
    }

    // Tercera edad (>= 60): 10% adicional general
    if (cliEdades[cli] >= 60)
    {
        double d60 = subtotal * 0.10;
        repartir(d60, subtotal, descLinea);
        registrarDescuento(nombres, montos, "Tercera edad 10%", d60);
    }

    double total = 0;
    for (int i = 0; i < NUM_PROD; i++)
        total += descLinea[i];

    // Los descuentos nunca pueden superar el subtotal
    if (total > subtotal)
    {
        double factor = subtotal / total;
        for (int i = 0; i < NUM_PROD; i++)
            descLinea[i] *= factor;
        total = subtotal;
    }
    return redondear(total);
}

// ==================================================
// PUNTOS, PAGO Y FACTURACION
// ==================================================

// Devuelve el valor del canje y los puntos usados (se aplica antes del ISV)
double calcularCanje(int puntos, int &usados)
{
    if (puntos >= 300)
    {
        usados = 300;
        return 200;
    }
    if (puntos >= 200)
    {
        usados = 200;
        return 120;
    }
    if (puntos >= 100)
    {
        usados = 100;
        return 50;
    }
    usados = 0;
    return 0;
}

// Procesa el pago. Devuelve true si se completo, false si se cancelo.
// recargo y metodo se devuelven por referencia.
bool procesarPago(double totalBase, int &metodo, double &recargo, double &totalFinal,
                  double &montoPagado, double &cambio, string &detalle)
{
    cout << "\n--- METODO DE PAGO ---\n";
    cout << "1. Efectivo\n2. Transferencia\n3. Tarjeta\n0. Cancelar\n";
    int op = leerEntero("Seleccione una opcion: ", 0, 3);
    if (op == 0)
        return false;
    metodo = op;
    recargo = 0;
    cambio = 0;
    totalFinal = totalBase;
    detalle = "";

    if (op == 1)
    {
        while (true)
        {
            montoPagado = leerMonto("Monto entregado (0 para cancelar): ");
            if (montoPagado == 0)
                return false;
            if (redondear(montoPagado) < totalFinal)
                cout << "Monto insuficiente.\n";
            else
                break;
        }
        cambio = redondear(montoPagado - totalFinal);
    }
    else if (op == 2)
    {
        cout << "Total a transferir: L." << fixed << setprecision(2) << totalFinal << "\n";
        while (true)
        {
            montoPagado = leerMonto("Monto transferido (0 para cancelar): ");
            if (montoPagado == 0)
                return false;
            if (fabs(montoPagado - totalFinal) > 0.005)
                cout << "El monto debe ser exacto.\n";
            else
                break;
        }
        string ref = leerTextoNoVacio("Numero de referencia: ");
        string origen = leerTextoNoVacio("Banco origen: ");
        string destino = leerTextoNoVacio("Banco destino: ");
        detalle = "Ref: " + ref + " | " + origen + " -> " + destino;
    }
    else
    {
        string num;
        while (true)
        {
            num = leerTextoNoVacio("Numero de tarjeta (16 digitos): ");
            bool ok = (num.length() == 16);
            for (size_t i = 0; i < num.length() && ok; i++)
                if (!isdigit(static_cast<unsigned char>(num[i])))
                    ok = false;
            if (ok)
                break;
            cout << "NUMERO DE TARJETA INVALIDO\n";
        }
        string banco = leerTextoNoVacio("Banco: ");
        recargo = redondear(totalBase * RECARGO_TARJETA);
        totalFinal = redondear(totalBase + recargo);
        montoPagado = totalFinal;
        // Solo se muestran los ultimos 4 digitos
        detalle = "Tarjeta ****" + num.substr(12) + " | " + banco;
    }
    return true;
}

// Muestra prefactura, cobra y registra la venta. Devuelve true si se factura.
bool facturar(int cli)
{
    double subtotal = redondear(subtotalCarrito());
    double descLinea[NUM_PROD];
    vector<string> nomDesc;
    vector<double> montoDesc;
    double descTotal = calcularDescuentos(cli, subtotal, descLinea, nomDesc, montoDesc);
    int puntosGanados = puntosCarrito();

    // Canje de puntos (antes del ISV)
    double valorCanje = 0;
    int puntosUsados = 0;
    cout << "\nPuntos acumulados del cliente: " << cliPuntos[cli] << "\n";
    if (cliPuntos[cli] >= 100)
    {
        if (leerSN("Desea canjear puntos? (S/N): ") == 'S')
        {
            valorCanje = calcularCanje(cliPuntos[cli], puntosUsados);
            if (valorCanje > subtotal - descTotal)
                valorCanje = redondear(subtotal - descTotal);
        }
    }

    double base = redondear(subtotal - descTotal - valorCanje);
    double isv = redondear(base * ISV);
    double totalL = redondear(base + isv);

    // Prefactura
    cout << "\n=============== PREFACTURA ===============\n";
    for (int i = 0; i < NUM_PROD; i++)
        if (carritoCant[i] > 0)
            cout << left << setw(32) << prodNombres[i] << right << setw(3) << carritoCant[i]
                 << " x " << setw(8) << fixed << setprecision(2) << prodPrecios[i]
                 << " = " << setw(9) << carritoCant[i] * prodPrecios[i] << "\n";
    cout << "------------------------------------------\n";
    cout << left << setw(34) << "Subtotal:" << right << setw(10) << subtotal << "\n";
    for (size_t i = 0; i < nomDesc.size(); i++)
        cout << "  - " << left << setw(40) << nomDesc[i] << right << setw(10) << montoDesc[i] << "\n";
    cout << left << setw(34) << "Total descuentos:" << right << setw(10) << descTotal << "\n";
    if (valorCanje > 0)
        cout << left << setw(34) << "Canje de puntos:" << right << setw(10) << valorCanje << "\n";
    cout << left << setw(34) << "Base imponible:" << right << setw(10) << base << "\n";
    cout << left << setw(34) << "ISV 15%:" << right << setw(10) << isv << "\n";
    cout << left << setw(34) << "TOTAL (Lps.):" << right << setw(10) << totalL << "\n";
    cout << left << setw(34) << "TOTAL (USD):" << right << setw(10) << redondear(totalL / TASA_USD) << "\n";
    cout << "Puntos que ganara con esta compra: " << puntosGanados << "\n";

    if (leerSN("\nDesea continuar con el pago? (S/N): ") == 'N')
        return false;

    // Limpia la pantalla al continuar con la facturacion
    limpiarPantalla();
    cout << "========== FACTURACION - " << cliNombres[cli] << " ==========\n";
    cout << "Total a pagar (sin recargos): L." << fixed << setprecision(2) << totalL << "\n";

    int metodo = 0;
    double recargo = 0, totalFinal = 0, pagado = 0, cambio = 0;
    string detalle;
    if (!procesarPago(totalL, metodo, recargo, totalFinal, pagado, cambio, detalle))
    {
        cout << "\nPago cancelado. El carrito se mantiene.\n";
        pausarPantalla();
        return false;
    }

    // --- Registro de la venta en matrices y acumuladores ---
    for (int i = 0; i < NUM_PROD; i++)
    {
        if (carritoCant[i] == 0)
            continue;
        double linea = carritoCant[i] * prodPrecios[i];
        double neto = linea - descLinea[i];
        ventas[i][0] += carritoCant[i];
        ventas[i][1] += neto;
        ventas[i][2] += descLinea[i];
        gananciaCat[prodCat[i]] += neto;
    }
    totalDescuentos += descTotal;
    totalISV += isv;
    totalVendido += totalFinal;
    totalRecargos += recargo;
    totalDescFinancieros += valorCanje;
    totalPuntosGenerados += puntosGanados;
    totalPuntosCanjeados += puntosUsados;
    cliPuntos[cli] = cliPuntos[cli] - puntosUsados + puntosGanados;
    conteoPago[metodo - 1]++;

    // Factura final detallada
    limpiarPantalla();
    string nombresMetodo[3] = {"Efectivo", "Transferencia", "Tarjeta"};
    cout << fixed << setprecision(2);
    cout << "\n==============================================================================\n";
    cout << "                     PUMA LUX TIME - FACTURA #" << numeroFactura << "\n";
    cout << "==============================================================================\n";
    cout << "Fecha: " << obtenerFecha() << "\n";
    cout << "Cliente: " << cliNombres[cli] << " (" << nombreTipo(cliTipos[cli]) << ")"
         << "  Edad: " << cliEdades[cli] << "  Sexo: " << cliSexos[cli] << "\n";
    cout << "Metodo de pago: " << nombresMetodo[metodo - 1] << "\n";
    if (!detalle.empty())
        cout << detalle << "\n";

    // Detalle de los productos comprados
    cout << "------------------------------------------------------------------------------\n";
    cout << left << setw(5) << "Cant" << setw(30) << "Producto" << right << setw(10) << "P.Unit"
         << setw(11) << "Subtotal" << setw(10) << "Desc." << setw(11) << "Neto" << "\n";
    cout << "------------------------------------------------------------------------------\n";
    for (int i = 0; i < NUM_PROD; i++)
    {
        if (carritoCant[i] == 0)
            continue;
        double linea = carritoCant[i] * prodPrecios[i];
        cout << left << setw(5) << carritoCant[i] << setw(30) << prodNombres[i] << right
             << setw(10) << prodPrecios[i] << setw(11) << linea
             << setw(10) << descLinea[i] << setw(11) << (linea - descLinea[i]) << "\n";
        cout << "     (" << categorias[prodCat[i]] << ", " << carritoCant[i] * prodPuntos[i] << " pts)\n";
    }
    cout << "------------------------------------------------------------------------------\n";

    // Descuentos y promociones aplicados
    if (!nomDesc.empty())
    {
        cout << "Descuentos y promociones aplicados:\n";
        for (size_t i = 0; i < nomDesc.size(); i++)
            cout << "  - " << left << setw(50) << nomDesc[i] << right << setw(10) << montoDesc[i] << "\n";
        cout << "------------------------------------------------------------------------------\n";
    }

    cout << left << setw(60) << "Subtotal:" << right << setw(14) << subtotal << "\n";
    cout << left << setw(60) << "Total descuentos:" << right << setw(14) << descTotal << "\n";
    if (valorCanje > 0)
        cout << left << setw(60) << "Canje de puntos:" << right << setw(14) << valorCanje << "\n";
    cout << left << setw(60) << "Base imponible:" << right << setw(14) << base << "\n";
    cout << left << setw(60) << "ISV 15%:" << right << setw(14) << isv << "\n";
    if (recargo > 0)
        cout << left << setw(60) << "Recargo tarjeta:" << right << setw(14) << recargo << "\n";
    cout << left << setw(60) << "TOTAL (Lps.):" << right << setw(14) << totalFinal << "\n";
    cout << left << setw(60) << "TOTAL (USD):" << right << setw(14) << redondear(totalFinal / TASA_USD) << "\n";
    if (metodo == 1)
    {
        cout << left << setw(60) << "Efectivo recibido:" << right << setw(14) << pagado << "\n";
        cout << left << setw(60) << "Cambio:" << right << setw(14) << cambio << "\n";
    }
    cout << "------------------------------------------------------------------------------\n";
    cout << "Puntos ganados: " << puntosGanados;
    if (puntosUsados > 0)
        cout << "  |  Puntos canjeados: " << puntosUsados;
    cout << "  |  Puntos totales: " << cliPuntos[cli] << "\n";
    cout << "                   Gracias por su compra en Puma Lux Time!\n";
    cout << "==============================================================================\n";

    numeroFactura++;
    for (int i = 0; i < NUM_PROD; i++)
        carritoCant[i] = 0; // Limpia el carrito
    pausarPantalla();
    return true;
}

// ==================================================
// MODULO DE COMPRAS
// ==================================================
void menuCompras()
{
    int cli = seleccionarCliente();
    if (cli == -1)
        return;

    while (true)
    {
        cout << "\n========== MODULO DE COMPRAS ==========\n";
        cout << "Fecha: " << obtenerFecha() << "\n";
        cout << "Cliente: " << cliNombres[cli] << " (" << nombreTipo(cliTipos[cli]) << ")\n";
        cout << "----------------------------------------\n";
        cout << "1. Agregar productos\n";
        cout << "2. Eliminar productos\n";
        cout << "3. Ver carrito y facturar\n";
        cout << "4. Regresar al menu principal\n";
        int op = leerEntero("Seleccione una opcion: ", 1, 4);

        if (op == 1)
            agregarAlCarrito();
        else if (op == 2)
            eliminarDelCarrito();
        else if (op == 3)
        {
            if (carritoVacio())
            {
                cout << "\nEl carrito esta vacio.\n";
                continue;
            }
            if (facturar(cli))
            {
                // Flujo del sistema: otro cliente
                if (leerSN("\nDesea ingresar otro cliente? (S/N): ") == 'S')
                {
                    cli = seleccionarCliente();
                    if (cli == -1)
                        return;
                }
                else
                    return;
            }
        }
        else
        {
            // Si salen con productos sin facturar, se regresan al inventario
            if (!carritoVacio())
            {
                vaciarCarritoAInventario();
                cout << "\nCompra cancelada: los productos regresaron al inventario.\n";
            }
            return;
        }
    }
}

// ==================================================
// MODULO DE ESTADISTICAS
// ==================================================
string construirEstadisticas()
{
    ostringstream s;
    s << fixed << setprecision(2);
    s << "========== ESTADISTICAS PUMA LUX TIME ==========\n";
    s << "Fecha: " << obtenerFecha() << "\n\n";

    int mas = -1, menos = -1, mayorIng = -1, mayorDesc = -1, menorInv = 0;
    for (int i = 0; i < NUM_PROD; i++)
    {
        if (ventas[i][0] > 0)
        {
            if (mas == -1 || ventas[i][0] > ventas[mas][0])
                mas = i;
            if (menos == -1 || ventas[i][0] < ventas[menos][0])
                menos = i;
            if (mayorIng == -1 || ventas[i][1] > ventas[mayorIng][1])
                mayorIng = i;
            if (mayorDesc == -1 || ventas[i][2] > ventas[mayorDesc][2])
                mayorDesc = i;
        }
        if (prodStock[i] < prodStock[menorInv])
            menorInv = i;
    }

    if (mas == -1)
    {
        s << "1. Producto mas vendido: sin ventas\n";
        s << "2. Producto menos vendido: sin ventas\n";
    }
    else
    {
        s << "1. Producto mas vendido: " << prodNombres[mas] << " (" << static_cast<int>(ventas[mas][0]) << " unidades)\n";
        s << "2. Producto menos vendido: " << prodNombres[menos] << " (" << static_cast<int>(ventas[menos][0]) << " unidades)\n";
    }
    s << "3. Ganancia por categoria:\n";
    for (int c = 0; c < NUM_CAT; c++)
        s << "     " << left << setw(12) << categorias[c] << right << "L." << gananciaCat[c] << "\n";
    s << "4. Total descuentos: L." << totalDescuentos << "\n";
    s << "5. Total ISV: L." << totalISV << "\n";
    s << "6. Total vendido: L." << totalVendido << "  /  USD " << redondear(totalVendido / TASA_USD) << "\n";

    int mp = 0;
    for (int i = 1; i < 3; i++)
        if (conteoPago[i] > conteoPago[mp])
            mp = i;
    string nombresMetodo[3] = {"Efectivo", "Transferencia", "Tarjeta"};
    if (conteoPago[mp] == 0)
        s << "7. Metodo de pago mas utilizado: sin ventas\n";
    else
        s << "7. Metodo de pago mas utilizado: " << nombresMetodo[mp] << " (" << conteoPago[mp] << " veces)\n";

    if (mayorIng == -1)
    {
        s << "8. Producto con mayor ingreso: sin ventas\n";
        s << "9. Producto con mayor descuento acumulado: sin ventas\n";
    }
    else
    {
        s << "8. Producto con mayor ingreso: " << prodNombres[mayorIng] << " (L." << ventas[mayorIng][1] << ")\n";
        s << "9. Producto con mayor descuento acumulado: " << prodNombres[mayorDesc] << " (L." << ventas[mayorDesc][2] << ")\n";
    }
    s << "10. Producto con menor inventario restante: " << prodNombres[menorInv] << " (" << prodStock[menorInv] << " unidades)\n";
    s << "11. Total de puntos generados: " << totalPuntosGenerados << "\n";
    s << "12. Total de puntos canjeados: " << totalPuntosCanjeados << "\n";
    s << "13. Total recargos por tarjeta: L." << totalRecargos << "\n";
    s << "14. Total descuentos financieros (canje de puntos): L." << totalDescFinancieros << "\n";
    return s.str();
}

void menuEstadisticas()
{
    string texto = construirEstadisticas();
    cout << "\n" << texto;
    if (leerSN("\nDesea descargar las estadisticas en un archivo TXT? (S/N): ") == 'S')
    {
        ofstream archivo("estadisticas.txt");
        if (archivo.is_open())
        {
            archivo << texto;
            archivo.close();
            cout << "Archivo estadisticas.txt creado correctamente.\n";
        }
        else
            cout << "No se pudo crear el archivo.\n";
    }
}

// ==================================================
// MENU PRINCIPAL
// ==================================================
int main()
{
    // Inicializa matriz de ventas, ganancias y carrito en cero
    for (int i = 0; i < NUM_PROD; i++)
    {
        carritoCant[i] = 0;
        for (int j = 0; j < 3; j++)
            ventas[i][j] = 0;
    }
    for (int c = 0; c < NUM_CAT; c++)
        gananciaCat[c] = 0;

    while (true)
    {
        cout << "\n****************************************************\n";
        cout << "     BIENVENIDOS A PUMA LUX TIME - JOYERIA\n";
        cout << "****************************************************\n";
        cout << "Fecha: " << obtenerFecha() << "\n";
        cout << "----------------------------------------------------\n";
        cout << "1. Clientes\n";
        cout << "2. Inventario\n";
        cout << "3. Comprar\n";
        cout << "4. Estadisticas\n";
        cout << "5. Salir\n";
        cout << "----------------------------------------------------\n";
        int opcion = leerEntero("Seleccione una opcion: ", 1, 5);

        switch (opcion)
        {
        case 1:
            menuClientes();
            break;
        case 2:
            mostrarInventario();
            break;
        case 3:
            menuCompras();
            break;
        case 4:
            menuEstadisticas();
            break;
        case 5:
            cout << "\nGracias por visitar Puma Lux Time!\n";
            return 0;
        }
    }
}
