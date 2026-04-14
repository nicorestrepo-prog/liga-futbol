#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <iomanip>

// Estructura para almacenar la configuración de la liga
struct ConfigLiga {
    std::string nombre_liga;
    int puntos_victoria;
    int puntos_empate;
    std::vector<std::string> equipos;
};

// Estructura para almacenar los datos de un equipo
struct Equipo {
    std::string nombre;
    int pj = 0;  // Partidos Jugados
    int pg = 0;  // Partidos Ganados
    int pe = 0;  // Partidos Empatados
    int pp = 0;  // Partidos Perdidos
    int gf = 0;  // Goles a Favor
    int gc = 0;  // Goles en Contra
    int puntos = 0; // Puntos Totales
};

// Estructura para almacenar los datos de un partido
struct Partido {
    std::string fecha;
    std::string equipo_local;
    std::string equipo_visitante;
    int goles_local;
    int goles_visitante;
};

// Función para leer la configuración desde un archivo
ConfigLiga leerConfig(const std::string &filename) {
    ConfigLiga config;
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "No se pudo abrir el archivo de configuración." << std::endl;
        exit(EXIT_FAILURE);
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.find("nombre_liga=") != std::string::npos) {
            config.nombre_liga = line.substr(line.find('=') + 1);
        } else if (line.find("puntos_victoria=") != std::string::npos) {
            config.puntos_victoria = std::stoi(line.substr(line.find('=') + 1));
        } else if (line.find("puntos_empate=") != std::string::npos) {
            config.puntos_empate = std::stoi(line.substr(line.find('=') + 1));
        } else if (line.find("equipo=") != std::string::npos) {
            config.equipos.push_back(line.substr(line.find('=') + 1));
        }
    }
    return config;
}

// Función para registrar un partido
void registrarPartido(ConfigLiga &config, std::vector<Equipo> &equipos) {
    std::cout << "Equipos disponibles:" << std::endl;
    for (int i = 0; i < config.equipos.size(); ++i) {
        std::cout << i + 1 << ". " << config.equipos[i] << std::endl;
    }

    int localIdx, visitanteIdx;
    std::cout << "Selecciona equipo local (número): ";
    std::cin >> localIdx;
    std::cout << "Selecciona equipo visitante (número): ";
    std::cin >> visitanteIdx;

    if (localIdx == visitanteIdx) {
        std::cerr << "Los equipos no pueden ser los mismos." << std::endl;
        return;
    }

    int golesLocal, golesVisitante;
    std::cout << "Ingrese goles local: ";
    std::cin >> golesLocal;
    std::cout << "Ingrese goles visitante: ";
    std::cin >> golesVisitante;

    // Guardar partido en partidos.txt
    std::ofstream partidosFile("data/partidos.txt", std::ios::app);
    partidosFile << "fecha," << config.equipos[localIdx - 1] << "," << config.equipos[visitanteIdx - 1] << "," << golesLocal << "," << golesVisitante << std::endl;

    // Actualizar estadísticas de equipos
    equipos[localIdx - 1].pj++;
    equipos[visitanteIdx - 1].pj++;
    equipos[localIdx - 1].gf += golesLocal;
    equipos[localIdx - 1].gc += golesVisitante;
    equipos[visitanteIdx - 1].gf += golesVisitante;
    equipos[visitanteIdx - 1].gc += golesLocal;

    if (golesLocal > golesVisitante) {
        equipos[localIdx - 1].pg++;
        equipos[visitanteIdx - 1].pp++;
        equipos[localIdx - 1].puntos += config.puntos_victoria;
    } else if (golesLocal < golesVisitante) {
        equipos[visitanteIdx - 1].pg++;
        equipos[localIdx - 1].pp++;
        equipos[visitanteIdx - 1].puntos += config.puntos_victoria;
    } else {
        equipos[localIdx - 1].pe++;
        equipos[visitanteIdx - 1].pe++;
        equipos[localIdx - 1].puntos += config.puntos_empate;
        equipos[visitanteIdx - 1].puntos += config.puntos_empate;
    }
}

// Función para mostrar la tabla de posiciones
void mostrarTabla(const std::vector<Equipo> &equipos) {
    std::cout << "#  Equipo              PJ  PG  PE  PP  GF  GC  DG  PTS" << std::endl;
    for (size_t i = 0; i < equipos.size(); ++i) {
        std::cout << std::setw(2) << i + 1 << " " 
                  << std::setw(20) << equipos[i].nombre << " "
                  << std::setw(3) << equipos[i].pj << " "
                  << std::setw(3) << equipos[i].pg << " "
                  << std::setw(3) << equipos[i].pe << " "
                  << std::setw(3) << equipos[i].pp << " "
                  << std::setw(3) << equipos[i].gf << " "
                  << std::setw(3) << equipos[i].gc << " "
                  << std::setw(3) << (equipos[i].gf - equipos[i].gc) << " "
                  << std::setw(3) << equipos[i].puntos << std::endl;
    }
}

// Función principal
int main() {
    ConfigLiga config = leerConfig("data/config.txt");
    std::vector<Equipo> equipos(config.equipos.size());

    // Inicializar equipos
    for (size_t i = 0; i < config.equipos.size(); ++i) {
        equipos[i].nombre = config.equipos[i];
    }

    int opcion;
    do {
        std::cout << config.nombre_liga << std::endl;
        std::cout << "1. Ver tabla de posiciones" << std::endl;
        std::cout << "2. Registrar resultado de un partido" << std::endl;
        std::cout << "3. Ver historial de jornadas" << std::endl;
        std::cout << "4. Ver todos los partidos jugados" << std::endl;
        std::cout << "5. Salir" << std::endl;
        std::cout << "Selecciona una opción: ";
        std::cin >> opcion;

        switch (opcion) {
            case 1:
                mostrarTabla(equipos);
                break;
            case 2:
                registrarPartido(config, equipos);
                break;
            case 3:
                // Aquí puedes implementar la vista de historial
                break;
            case 4:
                // Aquí puedes implementar la vista de partidos
                break;
            case 5:
                std::cout << "Saliendo..." << std::endl;
                break;
            default:
                std::cout << "Opción no válida." << std::endl;
                break;
        }
    } while (opcion != 5);

    return 0;
}