import os

def mostrar_directorios(ruta, nivel = 0):
    # Obtener el nombre del directorio o archivo
    nombre = os.path.basename(ruta)

    # Mostrar el nombre con indentación según el nivel
    print("  " * nivel + "─ " + nombre if os.path.isdir(ruta) else "  " * nivel + "└ " + nombre)

    # Si es un directorio, recorrer su contenido
    if os.path.isdir(ruta):
        for elemento in os.listdir(ruta):
            # Llamada recursiva para mostrar subdirectorios y archivos
            mostrar_directorios(os.path.join(ruta, elemento), nivel + 1)

# Bucle principal del programa
while True: 
    # Directorio de entrada
    while True:
        ruta_usuario = input("Enter directory: ").strip('"\'')

        if os.path.exists(ruta_usuario):
            break

        print("Wrong directory\n")

    # Mostrar el contenido de manera jerárquica
    mostrar_directorios(ruta_usuario)
    
    # Salto de línea al final de mostrar un directorio
    print()
