// SISTEMA INTELIGENTE DE GESTION DE PARQUEO VEHICULAR - VERSION AVANZADA
// Usa: funciones, matriz dinamica (new/delete), struct (anidado y con punteros),
//      string (find, substr, erase, length), cctype y archivos de texto (fstream)
#include <iostream>
#include <string>
#include <cctype>
#include <fstream>
using namespace std;

string TIPOS[4] = {"", "Auto", "Moto", "Discapacitado"};
float TARIFA[4] = {0, 5, 3, 0};  // soles por hora (Discapacitado = gratis)

struct Vehiculo {
    string placa;
    string propietario;
    string horaIngreso;  // formato HH:MM
};

struct Espacio {
    string codigo;  // A1, A2, B1...
    int tipo;       // 1=Auto, 2=Moto, 3=Discapacitado
    char estado;    // 'L'=Libre, 'O'=Ocupado, 'R'=Reservado
    Vehiculo v;     // struct anidado: vehiculo que ocupa o reserva el espacio
};

struct Parqueo {
    Espacio **mapa;  // matriz dinamica de espacios
    int F, C;
    int totalRegistrados;
    float recaudacion;
};

void guardarDatos(const Parqueo &p);  // prototipo (se define mas abajo)

// ---------------- FUNCIONES DE APOYO ----------------
string mayusculas(string s) {
    for (int i = 0; i < s.length(); i++)
        s[i] = toupper(s[i]);
    return s;
}

int minutos(string h) {  // "08:30" -> 510
    return ((h[0] - '0') * 10 + (h[1] - '0')) * 60 + (h[3] - '0') * 10 + (h[4] - '0');
}

string leerHora(string mensaje) {
    string h;
    bool valida;
    do {
        cout << mensaje;
        cin >> h;
        valida = h.length() == 5 && isdigit(h[0]) && isdigit(h[1]) && h[2] == ':'
                 && isdigit(h[3]) && isdigit(h[4]) && h < "24:00" && h[3] <= '5';
        if (!valida) cout << "Formato invalido (use HH:MM).\n";
    } while (!valida);
    return h;
}

int leerTipo() {
    int t;
    do {
        cout << "Tipo (1=Auto, 2=Moto, 3=Discapacitado): ";
        cin >> t;
    } while (t < 1 || t > 3);
    return t;
}

string campo(string &linea) {  // saca el primer campo separado por '|'
    int pos = linea.find("|");
    string c = linea.substr(0, pos);
    linea.erase(0, pos + 1);
    return c;
}

// ---------------- 1. GESTION DE ESPACIOS ----------------
void liberar(Parqueo &p) {
    for (int i = 0; i < p.F; i++) delete[] p.mapa[i];
    if (p.F > 0) delete[] p.mapa;
    p.F = 0;
}

void crearMatriz(Parqueo &p) {
    p.mapa = new Espacio*[p.F];
    for (int i = 0; i < p.F; i++) {
        p.mapa[i] = new Espacio[p.C];
        for (int j = 0; j < p.C; j++) {
            p.mapa[i][j].codigo = "";
            p.mapa[i][j].codigo += char('A' + i);  // fila = letra
            p.mapa[i][j].codigo += char('1' + j);  // columna = numero
            p.mapa[i][j].estado = 'L';
        }
    }
}

void configurar(Parqueo &p) {
    liberar(p);
    int F, C;
    do { cout << "Numero de filas (1-9): "; cin >> F; } while (F < 1 || F > 9);
    do { cout << "Numero de columnas (1-9): "; cin >> C; } while (C < 1 || C > 9);
    p.F = F;
    p.C = C;
    p.totalRegistrados = 0;
    p.recaudacion = 0;
    crearMatriz(p);
    for (int i = 0; i < p.F; i++)
        for (int j = 0; j < p.C; j++) {
            cout << "Espacio " << p.mapa[i][j].codigo << " - ";
            p.mapa[i][j].tipo = leerTipo();
        }
    guardarDatos(p);
    cout << "Parqueo configurado.\n";
}

void mostrarMapa(const Parqueo &p) {
    cout << "[L] Libre  [O] Ocupado  [R] Reservado\n";
    for (int i = 0; i < p.F; i++) {
        for (int j = 0; j < p.C; j++)
            cout << p.mapa[i][j].codigo << "-" << TIPOS[p.mapa[i][j].tipo].substr(0, 4)
                 << "[" << p.mapa[i][j].estado << "]\t";
        cout << endl;
    }
}

// Devuelve un puntero al espacio que cumple la condicion, o NULL si no existe
Espacio *buscarPlaca(Parqueo &p, string placa, char estado) {
    for (int i = 0; i < p.F; i++)
        for (int j = 0; j < p.C; j++)
            if (p.mapa[i][j].estado == estado && p.mapa[i][j].v.placa == placa)
                return &p.mapa[i][j];
    return NULL;
}

Espacio *buscarLibre(Parqueo &p, int tipo) {
    for (int i = 0; i < p.F; i++)
        for (int j = 0; j < p.C; j++)
            if (p.mapa[i][j].estado == 'L' && p.mapa[i][j].tipo == tipo)
                return &p.mapa[i][j];
    return NULL;
}

// ---------------- 5. ARCHIVOS ----------------
// Guarda parqueo.txt (estado de espacios) y vehiculos.txt (vehiculos dentro)
void guardarDatos(const Parqueo &p) {
    ofstream arch("parqueo.txt");
    arch << p.F << " " << p.C << " " << p.totalRegistrados << " " << p.recaudacion << endl;
    for (int i = 0; i < p.F; i++)
        for (int j = 0; j < p.C; j++) {
            string placa = "-";
            if (p.mapa[i][j].estado == 'R') placa = p.mapa[i][j].v.placa;
            arch << p.mapa[i][j].codigo << " " << p.mapa[i][j].tipo << " "
                 << p.mapa[i][j].estado << " " << placa << endl;
        }
    arch.close();

    ofstream archV("vehiculos.txt");  // ABC123|Carlos Perez|Auto|08:30|A1
    for (int i = 0; i < p.F; i++)
        for (int j = 0; j < p.C; j++)
            if (p.mapa[i][j].estado == 'O')
                archV << p.mapa[i][j].v.placa << "|" << p.mapa[i][j].v.propietario << "|"
                      << TIPOS[p.mapa[i][j].tipo] << "|" << p.mapa[i][j].v.horaIngreso << "|"
                      << p.mapa[i][j].codigo << endl;
    archV.close();
}

void cargarDatos(Parqueo &p) {
    ifstream arch("parqueo.txt");
    if (!arch.is_open()) {
        cout << "No existe parqueo.txt\n";
        return;
    }
    liberar(p);
    arch >> p.F >> p.C >> p.totalRegistrados >> p.recaudacion;
    crearMatriz(p);
    string placa;
    for (int i = 0; i < p.F; i++)
        for (int j = 0; j < p.C; j++) {
            arch >> p.mapa[i][j].codigo >> p.mapa[i][j].tipo >> p.mapa[i][j].estado >> placa;
            p.mapa[i][j].v.placa = placa;
        }
    arch.close();

    ifstream archV("vehiculos.txt");  // vuelve a ubicar los vehiculos dentro
    string linea;
    while (getline(archV, linea)) {
        Vehiculo v;
        v.placa = campo(linea);
        v.propietario = campo(linea);
        campo(linea);  // el tipo ya esta en el espacio
        v.horaIngreso = campo(linea);
        string codigo = linea;
        for (int i = 0; i < p.F; i++)
            for (int j = 0; j < p.C; j++)
                if (p.mapa[i][j].codigo == codigo) {
                    p.mapa[i][j].v = v;
                    p.mapa[i][j].estado = 'O';
                }
    }
    archV.close();
    cout << "Datos cargados.\n";
}

// ---------------- 2. REGISTRO DE VEHICULOS ----------------
void reservar(Parqueo &p) {
    string placa;
    cout << "Placa a reservar: ";
    cin >> placa;
    placa = mayusculas(placa);
    if (buscarPlaca(p, placa, 'O') != NULL || buscarPlaca(p, placa, 'R') != NULL) {
        cout << "Esa placa ya esta dentro o ya tiene reserva.\n";
        return;
    }
    Espacio *e = buscarLibre(p, leerTipo());
    if (e == NULL) {
        cout << "No hay espacios libres de ese tipo.\n";
        return;
    }
    e->estado = 'R';
    e->v.placa = placa;
    guardarDatos(p);
    cout << "Espacio " << e->codigo << " reservado para " << placa << endl;
}

void registrarIngreso(Parqueo &p) {
    string placa;
    cout << "Placa: ";
    cin >> placa;
    placa = mayusculas(placa);
    if (buscarPlaca(p, placa, 'O') != NULL) {  // validar duplicidad
        cout << "Error: esa placa ya esta dentro del parqueo.\n";
        return;
    }
    Espacio *e = buscarPlaca(p, placa, 'R');  // si tiene reserva, usa ese espacio
    if (e != NULL)
        cout << "Tiene reserva en " << e->codigo << endl;
    else
        e = buscarLibre(p, leerTipo());
    if (e == NULL) {
        cout << "No hay espacios libres de ese tipo.\n";
        return;
    }
    cout << "Nombre del propietario: ";
    cin.ignore();
    getline(cin, e->v.propietario);
    e->v.placa = placa;
    e->v.horaIngreso = leerHora("Hora de ingreso (HH:MM): ");
    e->estado = 'O';
    p.totalRegistrados++;
    guardarDatos(p);
    cout << "Espacio asignado: " << e->codigo << endl;
}

// ---------------- 3. SALIDA DE VEHICULOS ----------------
void registrarSalida(Parqueo &p) {
    string placa;
    cout << "Placa: ";
    cin >> placa;
    Espacio *e = buscarPlaca(p, mayusculas(placa), 'O');
    if (e == NULL) {
        cout << "Placa no encontrada.\n";
        return;
    }
    string salida;
    do {
        salida = leerHora("Hora de salida (HH:MM): ");
    } while (minutos(salida) < minutos(e->v.horaIngreso));

    int mins = minutos(salida) - minutos(e->v.horaIngreso);
    int horas = (mins + 59) / 60;  // fraccion de hora se cobra completa
    if (horas == 0) horas = 1;     // minimo 1 hora
    float pago = horas * TARIFA[e->tipo];
    cout << "Tiempo estacionado: " << horas << " hora(s)\n";
    cout << "Pago total: S/ " << pago << endl;
    p.recaudacion += pago;

    ofstream hist("historial.txt", ios::app);  // ABC123|08:00|10:00|10 soles
    hist << e->v.placa << "|" << e->v.horaIngreso << "|" << salida << "|" << pago << " soles" << endl;
    hist.close();

    e->estado = 'L';  // liberar espacio
    e->v.placa = "";
    guardarDatos(p);
}

// ---------------- 4. REPORTES ----------------
void espaciosDisponibles(const Parqueo &p) {
    int porTipo[4] = {0, 0, 0, 0};
    for (int i = 0; i < p.F; i++)
        for (int j = 0; j < p.C; j++)
            if (p.mapa[i][j].estado == 'L') porTipo[p.mapa[i][j].tipo]++;
    cout << "Espacios libres: " << porTipo[1] + porTipo[2] + porTipo[3] << endl;
    for (int t = 1; t <= 3; t++)
        cout << "  " << TIPOS[t] << ": " << porTipo[t] << endl;
}

void espaciosOcupados(const Parqueo &p) {
    int cont = 0;
    for (int i = 0; i < p.F; i++)
        for (int j = 0; j < p.C; j++)
            if (p.mapa[i][j].estado == 'O') {
                cout << p.mapa[i][j].codigo << " -> " << p.mapa[i][j].v.placa << endl;
                cont++;
            }
    cout << "Espacios ocupados: " << cont << endl;
}

void vehiculosRegistrados(const Parqueo &p) {
    cout << "Total de vehiculos registrados: " << p.totalRegistrados << endl;
    cout << "Vehiculos actualmente dentro:\n";
    cout << "PLACA\tPROPIETARIO\tINGRESO\tESPACIO\n";
    for (int i = 0; i < p.F; i++)
        for (int j = 0; j < p.C; j++)
            if (p.mapa[i][j].estado == 'O')
                cout << p.mapa[i][j].v.placa << "\t" << p.mapa[i][j].v.propietario << "\t"
                     << p.mapa[i][j].v.horaIngreso << "\t" << p.mapa[i][j].codigo << endl;
}

// ---------------- 6. MENU PRINCIPAL ----------------
int main() {
    Parqueo p;
    p.F = 0;
    int opcion;
    do {
        cout << "\n========= SISTEMA DE PARQUEO =========\n";
        cout << "1. Configurar parqueo\n";
        cout << "2. Mostrar mapa de parqueo\n";
        cout << "3. Registrar ingreso vehicular\n";
        cout << "4. Registrar salida vehicular\n";
        cout << "5. Mostrar espacios disponibles\n";
        cout << "6. Mostrar espacios ocupados\n";
        cout << "7. Mostrar vehiculos registrados\n";
        cout << "8. Mostrar recaudacion\n";
        cout << "9. Guardar datos\n";
        cout << "10. Cargar datos\n";
        cout << "11. Reservar espacio (adelantado)\n";
        cout << "0. Salir\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;
        if (p.F == 0 && opcion >= 2 && opcion != 10)
            cout << "Primero configure (1) o cargue (10) el parqueo.\n";
        else
            switch (opcion) {
            case 1: configurar(p); break;
            case 2: mostrarMapa(p); break;
            case 3: registrarIngreso(p); break;
            case 4: registrarSalida(p); break;
            case 5: espaciosDisponibles(p); break;
            case 6: espaciosOcupados(p); break;
            case 7: vehiculosRegistrados(p); break;
            case 8: cout << "Recaudacion total: S/ " << p.recaudacion << endl; break;
            case 9: guardarDatos(p); cout << "Datos guardados.\n"; break;
            case 10: cargarDatos(p); break;
            case 11: reservar(p); break;
            case 0: cout << "Saliendo...\n"; break;
            default: cout << "Opcion invalida!\n";
            }
    } while (opcion != 0);
    liberar(p);
    return 0;
}
