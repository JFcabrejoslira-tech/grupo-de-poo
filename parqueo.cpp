#include <iostream>
#include <string>
#include <cctype>
#include <fstream>
using namespace std;

string TIPOS[4] = {"", "Auto", "Moto", "Discapacitado"};
float TARIFA[4] = {0, 5, 3, 0};

struct Vehiculo {
    string placa;
    string propietario;
    string horaIngreso;
};

struct Espacio {
    string codigo;
    int tipo;
    char estado;
    Vehiculo v;
};

struct Parqueo {
    Espacio **mapa;
    int F, C;
    int totalRegistrados;
    float recaudacion;
};

void guardarDatos(const Parqueo &p);

string mayusculas(string s) {
    for (int i = 0; i < s.length(); i++)
        s[i] = toupper(s[i]);
    return s;
}

int minutos(string h) {
    return ((h[0] - '0') * 10 + (h[1] - '0')) * 60 + (h[3] - '0') * 10 + (h[4] - '0');
}

string leerHora(string mensaje) {
    int h, m;
    cout << mensaje << endl;
    do { cout << "  Hora (0-23): "; cin >> h; } while (h < 0 || h > 23);
    do { cout << "  Minutos (0-59): "; cin >> m; } while (m < 0 || m > 59);
    string hora = "";
    hora += char('0' + h / 10);
    hora += char('0' + h % 10);
    hora += ":";
    hora += char('0' + m / 10);
    hora += char('0' + m % 10);
    return hora;
}

int leerTipo() {
    int t;
    do {
        cout << "Tipo (1=Auto, 2=Moto, 3=Discapacitado): ";
        cin >> t;
    } while (t < 1 || t > 3);
    return t;
}

string campo(string &linea) {
    int pos = linea.find("|");
    string c = linea.substr(0, pos);
    linea.erase(0, pos + 1);
    return c;
}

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
            p.mapa[i][j].codigo += char('A' + i);
            p.mapa[i][j].codigo += char('1' + j);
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

    ofstream archV("vehiculos.txt");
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

    ifstream archV("vehiculos.txt");
    string linea;
    while (getline(archV, linea)) {
        Vehiculo v;
        v.placa = campo(linea);
        v.propietario = campo(linea);
        campo(linea);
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
    if (buscarPlaca(p, placa, 'O') != NULL) {
        cout << "Error: esa placa ya esta dentro del parqueo.\n";
        return;
    }
    Espacio *e = buscarPlaca(p, placa, 'R');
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
    e->v.horaIngreso = leerHora("Ingreso:");
    e->estado = 'O';
    p.totalRegistrados++;
    guardarDatos(p);
    cout << "Espacio asignado: " << e->codigo << " a las " << e->v.horaIngreso << endl;
}

void registrarSalida(Parqueo &p) {
    string placa;
    cout << "Placa: ";
    cin >> placa;
    Espacio *e = buscarPlaca(p, mayusculas(placa), 'O');
    if (e == NULL) {
        cout << "Placa no encontrada.\n";
        return;
    }
    cout << "Hora de ingreso: " << e->v.horaIngreso << endl;
    string salida = leerHora("Salida:");
    while (minutos(salida) < minutos(e->v.horaIngreso)) {
        cout << "La salida no puede ser antes del ingreso.\n";
        salida = leerHora("Salida:");
    }

    int mins = minutos(salida) - minutos(e->v.horaIngreso);
    int horas = (mins + 59) / 60;
    if (horas == 0) horas = 1;
    float pago = horas * TARIFA[e->tipo];
    cout << "Ingreso: " << e->v.horaIngreso << "  Salida: " << salida << endl;
    cout << "Tiempo estacionado: " << mins / 60 << " hora(s) y " << mins % 60 << " minuto(s)\n";
    cout << "Horas cobradas: " << horas << endl;
    cout << "Pago total: S/ " << pago << endl;
    p.recaudacion += pago;

    ofstream hist("historial.txt", ios::app);
    hist << e->v.placa << "|" << e->v.horaIngreso << "|" << salida << "|" << pago << " soles" << endl;
    hist.close();

    e->estado = 'L';
    e->v.placa = "";
    guardarDatos(p);
}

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
