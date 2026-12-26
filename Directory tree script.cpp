#include <iostream> // Entrada y salida estándar (cin, cout)
#include <filesystem> // Manejo moderno de rutas, directorios y archivos
#include <string> // Manejo de cadenas de texto
#include <vector> // Contenedor para listas de elementos
#include <algorithm> // Algoritmos como sort
#include <fstream> // Lectura y escritura de archivos

// VARIABLES GLOBALES
std::string nombre_script = "Directory tree script.exe"; // Nombre del script actual para excluirlo

// FUNCIONES
// Función que guarda el árbol de directorios en un archivo
void guardar_arbol_directorios(std::filesystem::path ruta_dir, std::ofstream& archivo_salida, std::string prefijo = "", int nivel = 0) {
    // Obtiene la lista de elementos en el directorio
    std::vector<std::filesystem::path> elementos;
    
    // Recorre todos los elementos del directorio
    for (const auto& elemento_iter : std::filesystem::directory_iterator(ruta_dir)) {
        elementos.push_back(elemento_iter.path());
    }
    
    // Filtra excluyendo el archivo de salida y el script actual
    std::vector<std::filesystem::path> elementos_filtrados;
    
    for (const auto& elemento_iter : elementos) {
        std::string nombre_elemento = elemento_iter.filename().string();
        
        if (nombre_elemento != nombre_script && elemento_iter != std::filesystem::path(archivo_salida ? "" : "")) {
            elementos_filtrados.push_back(elemento_iter);
        }
    }
    
    // Ordena los elementos: primero directorios, luego archivos
    std::sort(elementos_filtrados.begin(), elementos_filtrados.end(), [](const std::filesystem::path& a, const std::filesystem::path& b) {
        bool a_es_dir = std::filesystem::is_directory(a);
        bool b_es_dir = std::filesystem::is_directory(b);
        
        if (a_es_dir != b_es_dir) {
            return a_es_dir > b_es_dir;
        }
        
        return a.filename().string() < b.filename().string();
    });
    
    // Recorre todos los elementos ordenados
    for (size_t i = 0; i < elementos_filtrados.size(); i++) {
        // Determina el prefijo apropiado según si es el último elemento
        bool es_ultimo = (i == elementos_filtrados.size() - 1);
        std::string prefijo_actual = es_ultimo ? "└── " : "├── ";
        
        // Escribe el nombre del elemento en el archivo
        archivo_salida << prefijo << prefijo_actual << elementos_filtrados[i].filename().string() << "\n";
        
        // Si es un directorio, procesa recursivamente
        if (std::filesystem::is_directory(elementos_filtrados[i])) {
            // Construye el nuevo prefijo para los subelementos
            std::string nuevo_prefijo = prefijo + (es_ultimo ? "    " : "│   ");
            guardar_arbol_directorios(elementos_filtrados[i], archivo_salida, nuevo_prefijo, nivel + 1);
        }
    }
}

// PUNTO DE PARTIDA
int main() {
    // Obtiene la ruta del script actual
    std::filesystem::path ruta_script = std::filesystem::current_path();
    
    // Bucle principal del programa
    while (true) {
        // Solicitar directorio de entrada
        std::string directorio_entrada;
        std::cout << "Enter directory: ";
        std::getline(std::cin, directorio_entrada);
        
        // Elimina comillas alrededor de la ruta si existen
        if (directorio_entrada.size() >= 2 && (directorio_entrada.front() == '"' && directorio_entrada.back() == '"')) {
            directorio_entrada = directorio_entrada.substr(1, directorio_entrada.size() - 2);
        }
        
        // Verificar que el directorio exista
        if (!std::filesystem::is_directory(directorio_entrada)) {
            std::cout << "Wrong directory\n\n";
            
            continue; // Volver al inicio del ciclo While
        }
        
        try {
            // Obtener nombre de la carpeta base del directorio
            std::filesystem::path ruta_directorio_entrada = std::filesystem::absolute(directorio_entrada);
            std::string nombre_carpeta = ruta_directorio_entrada.filename().string();
            
            // Crear archivo de salida en el mismo directorio del script
            std::filesystem::path ruta_archivo_salida = ruta_script / (nombre_carpeta + ".txt");
            
            // Abre el archivo de salida en modo escritura
            std::ofstream archivo_salida(ruta_archivo_salida);
            
            // Escribe el nombre de la carpeta base
            archivo_salida << nombre_carpeta << "\n";
            
            // Guarda el árbol de directorios
            guardar_arbol_directorios(ruta_directorio_entrada, archivo_salida);
            
            archivo_salida.close();
            
            std::cout << "Directory generated\n\n";
        } catch (const std::exception& e) {
            std::cout << "Error\n\n";
        }
    }
    
    return 0;
}