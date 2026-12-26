import os # Funciones del sistema operativo para manejo de archivos y directorios

# VARIABLES GLOBALES
nombre_script = os.path.basename(__file__) # Nombre del script actual para excluirlo
ruta_script = os.path.dirname(os.path.abspath(__file__)) # Directorio donde se encuentra el script

# FUNCIONES
# Función que guarda el árbol de directorios en un archivo
def guardar_arbol_directorios(ruta_dir, archivo_salida, prefijo = "", nivel = 0):
    # Obtiene la lista de elementos en el directorio
    elementos = os.listdir(ruta_dir)
    
    # Filtra excluyendo el archivo de salida y el script actual
    elementos_filtrados = [elem for elem in elementos if elem != os.path.basename(archivo_salida.name) and elem != nombre_script]
    
    # Ordena los elementos: primero directorios, luego archivos
    elementos_ordenados = sorted(elementos_filtrados, key = lambda x: (not os.path.isdir(os.path.join(ruta_dir, x)), x))
    
    # Recorre todos los elementos
    for i, nombre_elemento in enumerate(elementos_ordenados):
        # Construye la ruta completa
        ruta_completa = os.path.join(ruta_dir, nombre_elemento)
        
        # Determina el prefijo apropiado según si es el último elemento
        es_ultimo = i == len(elementos_ordenados) - 1
        prefijo_actual = "└── " if es_ultimo else "├── "
        
        # Escribe el nombre del elemento en el archivo
        archivo_salida.write(prefijo + prefijo_actual + nombre_elemento + "\n")
        
        # Si es un directorio, procesa recursivamente
        if os.path.isdir(ruta_completa):
            # Construye el nuevo prefijo para los subelementos
            nuevo_prefijo = prefijo + ("    " if es_ultimo else "│   ")
            guardar_arbol_directorios(ruta_completa, archivo_salida, nuevo_prefijo, nivel + 1)

# PUNTO DE PARTIDA
# Bucle principal del programa
while True:
    # Solicitar directorio de entrada
    directorio_entrada = input("Enter directory: ").strip('"\'')
    
    # Verificar que el directorio exista
    if not os.path.isdir(directorio_entrada):
        print("Wrong directory\n")
        
        continue # Volver al inicio del ciclo While
    
    try:
        # Obtener nombre de la carpeta base del directorio
        nombre_carpeta = os.path.basename(os.path.abspath(directorio_entrada))
        
        # Crear archivo de salida en el mismo directorio del script
        ruta_archivo_salida = os.path.join(ruta_script, f"{nombre_carpeta}.txt")
        
        # Abre el archivo de salida en modo escritura
        with open(ruta_archivo_salida, 'w', encoding = 'utf-8') as archivo_salida:
            # Escribe el nombre de la carpeta base
            archivo_salida.write(nombre_carpeta + "\n")
            
            # Guarda el árbol de directorios
            guardar_arbol_directorios(directorio_entrada, archivo_salida)
        
        print("Directory generated\n")
    except Exception as e:
        print("Error\n")