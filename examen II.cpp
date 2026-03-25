#include <iostream>
#include <string.h>
using namespace std;

// CLIENTES
int idClientes[50+1];
string nombreClientes[50+1];
int totalClientes = 0;

// MEDICOS
int idMedicos[50+1];
string nombreMedicos[50+1];
string especialidadMedicos[50+1];
int totalMedicos = 0;

// CITAS
int citaCliente[50+1];
int citaMedico[50+1];
int citaDia[50+1];
int citaHora[50+1];
int totalCitas = 0;

// MATRIZ AGENDA
int agenda[7][10][50];

// DIAS
string dias[7] = {
    "Lunes","Martes","Miercoles","Jueves","Viernes","Sabado","Domingo"
};

// HORAS
string horas[10] = {
    "7:00 AM","8:00 AM","9:00 AM","10:00 AM",
    "11:00 AM","12:00 PM","1:00 PM","2:00 PM",
    "3:00 PM","4:00 PM"
};

// VALIDACIONES
int existeCliente(int id) {
    for (int i = 0; i < totalClientes; i++) {
        if (idClientes[i] == id) return 1;
    }
    return 0;
}

int existeMedico(int id) {
    for (int i = 0; i < totalMedicos; i++) {
        if (idMedicos[i] == id) return 1;
    }
    return 0;
}

int posicionMedico(int id) {
    for (int i = 0; i < totalMedicos; i++) {
        if (idMedicos[i] == id) return i;
    }
    return -1;
}

// REGISTRAR CLIENTE
void registrarCliente() {
    int id;
    string nombre;

    if (totalClientes >= 50) {
        cout << "Limite alcanzado\n";
        return;
    }

    cout << "\nID Cliente: ";
    cin >> id;

    if (existeCliente(id)) {
        cout << "ERROR: ID ya existe\n";
        return;
    }

    cout << "Nombre: ";
    cin >> nombre;

    idClientes[totalClientes] = id;
    nombreClientes[totalClientes] = nombre;
    totalClientes++;
}

// REGISTRAR MEDICO
void registrarMedico() {
    int id;
    string nombre, especialidad;

    if (totalMedicos >= 50) {
        cout << "Limite alcanzado\n";
        return;
    }

    cout << "\nID Medico: ";
    cin >> id;

    if (existeMedico(id)) {
        cout << "ERROR: ID ya existe\n";
        return;
    }

    cout << "Nombre: ";
    cin >> nombre;

    cout << "Especialidad: ";
    cin >> especialidad;

    idMedicos[totalMedicos] = id;
    nombreMedicos[totalMedicos] = nombre;
    especialidadMedicos[totalMedicos] = especialidad;
    totalMedicos++;
}

// CREAR CITA
void crearCita() {
    int idC, idM, dia, hora;

    if (totalCitas >= 50) {
        cout << "Limite alcanzado\n";
        return;
    }

    cout << "ID Cliente: ";
    cin >> idC;

    if (!existeCliente(idC)) {
        cout << "Cliente no existe\n";
        return;
    }

    cout << "ID Medico: ";
    cin >> idM;

    if (!existeMedico(idM)) {
        cout << "Medico no existe\n";
        return;
    }

    int posM = posicionMedico(idM);

    cout << "Seleccione dia:\n";
    for (int i = 0; i < 7; i++) {
        cout << i << ". " << dias[i] << endl;
    }
    cin >> dia;

    if (dia < 0 || dia > 6) {
        cout << "Dia invalido\n";
        return;
    }

    cout << "Seleccione hora:\n";
    for (int i = 0; i < 10; i++) {
        cout << i << ". " << horas[i] << endl;
    }
    cin >> hora;

    if (hora < 0 || hora > 9) {
        cout << "Hora invalida\n";
        return;
    }

    if (agenda[dia][hora][posM] == 1) {
        cout << "Ese medico ya tiene cita en esa hora\n";
        return;
    }

    for (int i = 0; i < totalCitas; i++) {
        if (citaCliente[i] == idC && citaDia[i] == dia && citaHora[i] == hora) {
            cout << "El cliente ya tiene cita en ese horario\n";
            return;
        }
    }

    agenda[dia][hora][posM] = 1;

    citaCliente[totalCitas] = idC;
    citaMedico[totalCitas] = idM;
    citaDia[totalCitas] = dia;
    citaHora[totalCitas] = hora;
    totalCitas++;

    cout << "Cita registrada correctamente\n";
}

// MOSTRAR AGENDA
void mostrarAgenda() {
    cout << "\n--- AGENDA SEMANAL ---\n";

    for (int i = 0; i < 7; i++) {
        cout << dias[i] << ": ";
        for (int j = 0; j < 10; j++) {

            int ocupado = 0;

            for (int m = 0; m < totalMedicos; m++) {
                if (agenda[i][j][m] == 1) {
                    ocupado = 1;
                }
            }

            if (ocupado)
                cout << "[X] ";
            else
                cout << "[ ] ";
        }
        cout << endl;
    }
}

// MOSTRAR CITAS
void mostrarCitas() {
    cout << "\n--- LISTA DE CITAS ---\n";

    for (int i = 0; i < totalCitas; i++) {
        cout << "Cliente: " << nombreClientes[i]
             << " | Medico: " << nombreMedicos[i]
             << " | Dia: " << dias[citaDia[i]]
             << " | Hora: " << horas[citaHora[i]] << endl;
    }
}

// MENU
void menu() {
    int op;
    do {
        cout << "\n--- Clinica UTC ---\n";
        cout << "1. Registrar Cliente\n";
        cout << "2. Registrar Medico\n";
        cout << "3. Crear Cita\n";
        cout << "4. Ver Agenda\n";
        cout << "5. Ver Citas\n";
        cout << "0. Salir\n";
        cin >> op;

        switch(op) {
            case 1: registrarCliente(); break;
            case 2: registrarMedico(); break;
            case 3: crearCita(); break;
            case 4: mostrarAgenda(); break;
            case 5: mostrarCitas(); break;
        }

    } while(op != 0);
}

int main() {
    menu();
    return 0;
}
