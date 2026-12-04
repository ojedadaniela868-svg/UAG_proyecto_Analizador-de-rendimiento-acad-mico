#include <stdio.h>
#include <string.h>
#include "main.h"

void mostrar_menu_principal(void) {
    printf("\n=== SISTEMA DE GESTION DEL DESEMPENO ESCOLAR ===\n");
    printf("1. Iniciar sesion como Docente\n");
    printf("2. Iniciar sesion como Coordinador\n");
    printf("3. Iniciar sesion como Alumno\n");
    printf("4. Registrar usuario\n");
    printf("0. Salir\n");
    printf("Seleccione una opcion: ");
}

void registrar_nuevo_usuario(Usuario usuarios[], int *total_usuarios) {
    int id, pin, rol, i;
    char nombre[60];

    printf("\n--- REGISTRO DE USUARIO ---\n");
    printf("ID / Registro: ");
    scanf("%d", &id);

    for (i = 0; i < *total_usuarios; i++) {
        if (usuarios[i].id_usuario == id) {
            printf("[!] Ese ID / Registro ya esta registrado.\n");
            return;
        }
    }

    printf("PIN numerico: ");
    scanf("%d", &pin);
    printf("Rol (1 = Docente, 2 = Coordinador, 3 = Alumno): ");
    scanf("%d", &rol);
    printf("Nombre completo: ");
    scanf(" %59[^\n]", nombre);

    if (registrar_usuario(usuarios, total_usuarios, MAX_USUARIOS, id, pin, rol, nombre)) {
        printf("[SUCCESS] Usuario registrado.\n");
    } else {
        printf("[!] No se pudo registrar el usuario.\n");
    }
}

int seleccionar_grupo(Grupo grupos[], int total_grupos, const char *titulo) {
    int i, sel;

    if (total_grupos <= 0) {
        printf("\n[!] Aun no hay grupos/materias creados.\n");
        return -1;
    }

    printf("\n--- %s ---\n", titulo);
    for (i = 0; i < total_grupos; i++) {
        printf("%d. Grupo: %s | Materia: %s (Docente: %s)\n",
               i + 1, grupos[i].nombre, grupos[i].materia, grupos[i].docente);
    }
    printf("0. Cancelar\n");
    printf("Seleccione el numero de grupo: ");
    scanf("%d", &sel);

    if (sel < 1 || sel > total_grupos) {
        printf("[!] Seleccion cancelada o no valida.\n");
        return -1;
    }

    return sel - 1;
}

int seleccionar_grupo_docente(Grupo grupos[], int total_grupos, int id_docente, const char *titulo) {
    int indices[MAX_GRUPOS];
    int total_encontrados = 0;
    int i, g, sel;

    for (i = 0; i < total_grupos; i++) {
        if (grupos[i].id_docente == id_docente) {
            indices[total_encontrados] = i;
            total_encontrados++;
        }
    }

    if (total_encontrados == 0) {
        printf("\n[!] No tienes grupos/materias asignados.\n");
        return -1;
    }

    printf("\n--- %s ---\n", titulo);
    for (i = 0; i < total_encontrados; i++) {
        g = indices[i];
        printf("%d. Grupo: %s | Materia: %s (Docente: %s)\n",
               i + 1, grupos[g].nombre, grupos[g].materia, grupos[g].docente);
    }
    printf("0. Cancelar\n");
    printf("Seleccione el numero de grupo: ");
    scanf("%d", &sel);

    if (sel < 1 || sel > total_encontrados) {
        printf("[!] Seleccion cancelada o no valida.\n");
        return -1;
    }

    return indices[sel - 1];
}

int seleccionar_grupo_alumno(Grupo grupos[], int total_grupos, int reg_alumno, int id_docente, const char *titulo) {
    int indices[MAX_GRUPOS];
    int total_encontrados = 0;
    int g, i, sel;

    for (g = 0; g < total_grupos; g++) {
        if (grupos[g].id_docente != id_docente) {
            continue;
        }
        for (i = 0; i < grupos[g].total_estudiantes; i++) {
            if (grupos[g].estudiantes[i].registro == reg_alumno) {
                indices[total_encontrados] = g;
                total_encontrados++;
                break;
            }
        }
    }

    if (total_encontrados == 0) {
        printf("\n[!] El alumno con registro %d no esta enlazado en ninguno de tus grupos.\n", reg_alumno);
        return -1;
    }

    printf("\n--- %s ---\n", titulo);
    for (i = 0; i < total_encontrados; i++) {
        g = indices[i];
        printf("%d. Grupo: %s | Materia: %s\n", i + 1, grupos[g].nombre, grupos[g].materia);
    }
    printf("0. Cancelar\n");
    printf("Para que grupo es?: ");
    scanf("%d", &sel);

    if (sel < 1 || sel > total_encontrados) {
        printf("[!] Seleccion cancelada o no valida.\n");
        return -1;
    }

    return indices[sel - 1];
}

void crear_grupo_materia(Grupo grupos[], Materia materias[], int *total_grupos, Sesion *sesion) {
    int idx;

    if (*total_grupos >= MAX_GRUPOS) {
        printf("[!] Limite maximo de grupos alcanzado.\n");
        return;
    }

    idx = *total_grupos;
    printf("\n--- CREAR NUEVO GRUPO Y MATERIA ---\n");
    printf("Nombre del grupo: ");
    scanf(" %29[^\n]", grupos[idx].nombre);
    printf("Nombre de la materia: ");
    scanf(" %49[^\n]", materias[idx].nombre);
    strcpy(grupos[idx].materia, materias[idx].nombre);
    strcpy(grupos[idx].docente, sesion->nombre_completo);
    grupos[idx].id_docente = sesion->id_usuario;
    printf("Periodo academico: ");
    scanf(" %29[^\n]", grupos[idx].periodo);
    grupos[idx].total_estudiantes = 0;

    configurar_ponderaciones(&materias[idx]);
    (*total_grupos)++;
    printf("[SUCCESS] Grupo '%s' (%s) creado correctamente.\n", grupos[idx].nombre, grupos[idx].materia);
}

void registrar_estudiante_grupo(Grupo grupos[], int total_grupos, const Usuario usuarios[], int total_usuarios, int id_docente) {
    int idx, reg, i, g, pos_usuario = -1;

    if (total_grupos <= 0) {
        printf("\n[!] Primero debes crear al menos un grupo.\n");
        return;
    }

    printf("\n--- VINCULAR ALUMNO A UN GRUPO ---\n");
    printf("ID / Registro del alumno: ");
    scanf("%d", &reg);

    for (i = 0; i < total_usuarios; i++) {
        if (usuarios[i].id_usuario == reg && usuarios[i].rol == ROL_ALUMNO) {
            pos_usuario = i;
            break;
        }
    }

    if (pos_usuario == -1) {
        printf("[!] Registro invalidado: el alumno con registro %d no esta dado de alta en el sistema.\n", reg);
        return;
    }

    g = seleccionar_grupo_docente(grupos, total_grupos, id_docente, "PARA QUE GRUPO DESEAS AGREGAR AL ALUMNO?");
    if (g == -1) return;

    if (grupos[g].total_estudiantes >= MAX_ESTUDIANTES) {
        printf("[!] El grupo esta lleno.\n");
        return;
    }

    for (i = 0; i < grupos[g].total_estudiantes; i++) {
        if (grupos[g].estudiantes[i].registro == reg) {
            printf("[!] Ese alumno ya esta enlazado en ese grupo.\n");
            return;
        }
    }

    idx = grupos[g].total_estudiantes;
    grupos[g].estudiantes[idx].registro = reg;
    strncpy(grupos[g].estudiantes[idx].nombre, usuarios[pos_usuario].nombre_completo, 29);
    grupos[g].estudiantes[idx].nombre[29] = '\0';
    strcpy(grupos[g].estudiantes[idx].apellido_paterno, "");
    strcpy(grupos[g].estudiantes[idx].apellido_materno, "");
    grupos[g].estudiantes[idx].semestre = 1;
    strcpy(grupos[g].estudiantes[idx].carrera, "General");
    grupos[g].estudiantes[idx].num_sanciones = 0;
    grupos[g].estudiantes[idx].total_actividades = 0;
    grupos[g].total_estudiantes++;

    printf("[SUCCESS] Alumno '%s' (Registro: %d) enlazado al grupo %s.\n",
           grupos[g].estudiantes[idx].nombre, reg, grupos[g].nombre);
}

void agregar_actividad_alumno(Grupo grupos[], int total_grupos, int id_docente) {
    int reg, g, i, idx_act;

    printf("\n--- REGISTRAR ACTIVIDAD / CALIFICACION A ALUMNO ---\n");
    printf("ID / Registro del alumno: ");
    scanf("%d", &reg);

    g = seleccionar_grupo_alumno(grupos, total_grupos, reg, id_docente, "SELECCIONAR GRUPO DEL ALUMNO");
    if (g == -1) return;

    for (i = 0; i < grupos[g].total_estudiantes; i++) {
        if (grupos[g].estudiantes[i].registro == reg) {
            if (grupos[g].estudiantes[i].total_actividades >= MAX_ACTIVIDADES) {
                printf("[!] Limite de actividades alcanzado.\n");
                return;
            }
            idx_act = grupos[g].estudiantes[i].total_actividades;
            printf("ID de actividad: ");
            scanf("%d", &grupos[g].estudiantes[i].actividades[idx_act].id);
            printf("Nombre de actividad: ");
            scanf(" %49[^\n]", grupos[g].estudiantes[i].actividades[idx_act].nombre);
            printf("Fecha limite (AAAA-MM-DD): ");
            scanf(" %19[^\n]", grupos[g].estudiantes[i].actividades[idx_act].fecha_limite);
            printf("Categoria (1 = Examen, 2 = Tarea, 3 = Proyecto): ");
            scanf("%d", &grupos[g].estudiantes[i].actividades[idx_act].categoria);
            printf("Ya esta calificada? (1 = Si, 0 = Pendiente/Prorroga): ");
            scanf("%d", &grupos[g].estudiantes[i].actividades[idx_act].evaluada);

            if (grupos[g].estudiantes[i].actividades[idx_act].evaluada == 1) {
                printf("Calificacion (0 a 100): ");
                scanf("%f", &grupos[g].estudiantes[i].actividades[idx_act].calificacion);
                grupos[g].estudiantes[i].actividades[idx_act].pendiente = 0;
            } else {
                grupos[g].estudiantes[i].actividades[idx_act].calificacion = 0.0f;
                grupos[g].estudiantes[i].actividades[idx_act].pendiente = 1;
            }

            grupos[g].estudiantes[i].total_actividades++;
            printf("[SUCCESS] Actividad registrada en %s (%s).\n", grupos[g].nombre, grupos[g].materia);
            return;
        }
    }
}

void modificar_nota_alumno(Grupo grupos[], int total_grupos, int id_docente) {
    int reg, g, i, id_act;
    float nota;

    printf("\n--- MODIFICAR CALIFICACION MANUAL ---\n");
    printf("ID / Registro del alumno: ");
    scanf("%d", &reg);

    g = seleccionar_grupo_alumno(grupos, total_grupos, reg, id_docente, "SELECCIONAR GRUPO DEL ALUMNO");
    if (g == -1) return;

    printf("ID actividad: ");
    scanf("%d", &id_act);
    printf("Nueva nota (0 a 100): ");
    scanf("%f", &nota);

    for (i = 0; i < grupos[g].total_estudiantes; i++) {
        if (grupos[g].estudiantes[i].registro == reg) {
            modificar_calificacion_manual(&grupos[g].estudiantes[i], id_act, nota);
            return;
        }
    }
}

void menu_docente(Grupo grupos[], Materia materias[], int *total_grupos, Sesion *sesion, const Usuario usuarios[], int total_usuarios) {
    int op = -1;
    int i, g;

    if (!verificar_acceso_rol(sesion, ROL_DOCENTE)) return;

    while (op != 0) {
        printf("\n--- MENU DOCENTE ---\n");
        printf("1. Crear nuevo grupo y materia\n");
        printf("2. Editar ponderaciones de un grupo\n");
        printf("3. Enlazar alumno a un grupo\n");
        printf("4. Registrar actividad / calificacion a un alumno\n");
        printf("5. Modificar calificacion manual de un alumno\n");
        printf("6. Ver promedios provisionales de un grupo\n");
        printf("0. Cerrar sesion\n");
        printf("Opcion: ");
        scanf("%d", &op);

        if (op == 1) {
            crear_grupo_materia(grupos, materias, total_grupos, sesion);
        } else if (op == 2) {
            g = seleccionar_grupo_docente(grupos, *total_grupos, sesion->id_usuario, "SELECCIONAR GRUPO PARA PONDERACIONES");
            if (g != -1) {
                configurar_ponderaciones(&materias[g]);
            }
        } else if (op == 3) {
            registrar_estudiante_grupo(grupos, *total_grupos, usuarios, total_usuarios, sesion->id_usuario);
        } else if (op == 4) {
            agregar_actividad_alumno(grupos, *total_grupos, sesion->id_usuario);
        } else if (op == 5) {
            modificar_nota_alumno(grupos, *total_grupos, sesion->id_usuario);
        } else if (op == 6) {
            g = seleccionar_grupo_docente(grupos, *total_grupos, sesion->id_usuario, "SELECCIONAR GRUPO PARA VER PROMEDIOS");
            if (g != -1) {
                calcular_promedio_con_criterios(&materias[g]);
                printf("\n--- PROMEDIOS PROVISIONALES [%s - %s] ---\n", grupos[g].nombre, grupos[g].materia);
                if (grupos[g].total_estudiantes == 0) {
                    printf("No hay alumnos enlazados en este grupo.\n");
                }
                for (i = 0; i < grupos[g].total_estudiantes; i++) {
                    printf("  Registro %d (%s): %.2f\n",
                           grupos[g].estudiantes[i].registro,
                           grupos[g].estudiantes[i].nombre,
                           calcular_promedio_provisional(&grupos[g].estudiantes[i], &materias[g]));
                }
            }
        }
    }
}

void menu_coordinador(Grupo grupos[], Materia materias[], int total_grupos, Sesion *sesion) {
    int op = -1;
    int i, g, en_riesgo;
    float suma, prom;

    if (!verificar_acceso_rol(sesion, ROL_COORDINADOR)) return;

    while (op != 0) {
        printf("\n========================================\n");
        printf("            MENU COORDINADOR            \n");
        printf("========================================\n");
        printf("  1. Consultar resumen general de grupos\n");
        printf("  2. Consultar detalle y alertas de un grupo\n");
        printf("  0. Cerrar sesion\n");
        printf("----------------------------------------\n");
        printf("Opcion: ");
        scanf("%d", &op);

        if (op == 1) {
            if (total_grupos == 0) {
                printf("\n[!] No hay grupos registrados en el sistema.\n");
            } else {
                printf("\n========================================\n");
                printf("      RESUMEN GENERAL DE GRUPOS (%d)    \n", total_grupos);
                printf("========================================\n");
                for (g = 0; g < total_grupos; g++) {
                    consultar_datos_grupo(&grupos[g]);
                    mostrar_estadisticas_inscritos(&grupos[g]);
                }
            }
        } else if (op == 2) {
            g = seleccionar_grupo(grupos, total_grupos, "SELECCIONAR GRUPO A INSPECCIONAR");
            if (g != -1) {
                consultar_datos_grupo(&grupos[g]);
                mostrar_estadisticas_inscritos(&grupos[g]);

                suma = 0.0f;
                en_riesgo = 0;
                for (i = 0; i < grupos[g].total_estudiantes; i++) {
                    prom = calcular_calificacion_final_rd(&grupos[g].estudiantes[i], &materias[g]);
                    suma += prom;
                    if (prom < 70.0f) {
                        en_riesgo++;
                    }
                }

                printf("\n----------------------------------------\n");
                printf("          INDICADORES Y ALERTAS         \n");
                printf("----------------------------------------\n");
                if (grupos[g].total_estudiantes > 0) {
                    printf("  Promedio general del grupo : %.2f\n", suma / grupos[g].total_estudiantes);
                } else {
                    printf("  Promedio general del grupo : Sin alumnos\n");
                }

                if (en_riesgo > 0) {
                    printf("  [!] ALERTA: %d alumno(s) debajo de 70.0\n", en_riesgo);
                } else {
                    printf("  Estado: Sin alumnos en riesgo\n");
                }
                printf("----------------------------------------\n");
            }
        }
    }
}

void menu_alumno(Grupo grupos[], Materia materias[], int total_grupos, Sesion *sesion) {
    int op = -1;
    int g, i, j, encontrado;
    float meta;

    if (!verificar_acceso_rol(sesion, ROL_ALUMNO)) return;

    while (op != 0) {
        printf("\n========================================\n");
        printf("              MENU ALUMNO               \n");
        printf("========================================\n");
        printf("  1. Ver calificacion final y criterios\n");
        printf("  2. Ver actividades y fechas limite\n");
        printf("  3. Simular calificacion\n");
        printf("  0. Cerrar sesion\n");
        printf("----------------------------------------\n");
        printf("Opcion: ");
        scanf("%d", &op);

        if (op == 1) {
            encontrado = 0;
            for (g = 0; g < total_grupos; g++) {
                for (i = 0; i < grupos[g].total_estudiantes; i++) {
                    if (grupos[g].estudiantes[i].registro == sesion->id_usuario &&
                        validar_privacidad_alumno(sesion, grupos[g].estudiantes[i].registro)) {
                        encontrado = 1;
                        printf("\n========================================\n");
                        printf("  Grupo   : %s\n", grupos[g].nombre);
                        printf("  Materia : %s\n", grupos[g].materia);
                        printf("========================================\n");
                        calcular_promedio_con_criterios(&materias[g]);
                        printf("  Calificacion final acumulada : %.2f\n",
                               calcular_calificacion_final_rd(&grupos[g].estudiantes[i], &materias[g]));
                        printf("  Promedio provisional         : %.2f\n",
                               calcular_promedio_provisional(&grupos[g].estudiantes[i], &materias[g]));
                        printf("========================================\n");
                    }
                }
            }
            if (!encontrado) {
                printf("\n[!] Aun no estas enlazado a ningun grupo.\n");
            }
        } else if (op == 2) {
            encontrado = 0;
            for (g = 0; g < total_grupos; g++) {
                for (i = 0; i < grupos[g].total_estudiantes; i++) {
                    if (grupos[g].estudiantes[i].registro == sesion->id_usuario &&
                        validar_privacidad_alumno(sesion, grupos[g].estudiantes[i].registro)) {
                        encontrado = 1;
                        printf("\n--- ACTIVIDADES DE %s (%s) ---\n", grupos[g].materia, grupos[g].nombre);
                        if (grupos[g].estudiantes[i].total_actividades == 0) {
                            printf("No tienes actividades registradas en esta materia.\n");
                        }
                        for (j = 0; j < grupos[g].estudiantes[i].total_actividades; j++) {
                            mostrar_metadatos_tarea(&grupos[g].estudiantes[i].actividades[j]);
                        }
                    }
                }
            }
            if (!encontrado) {
                printf("\n[!] Aun no estas enlazado a ningun grupo.\n");
            }
        } else if (op == 3) {
            g = seleccionar_grupo(grupos, total_grupos, "SELECCIONAR MATERIA PARA SIMULAR");
            if (g != -1) {
                printf("Nota deseada (0 a 100): ");
                scanf("%f", &meta);
                simular_calificacion(&materias[g], meta);
            }
        }
    }
}

int main(void) {
    Grupo grupos[MAX_GRUPOS];
    Materia materias[MAX_GRUPOS];
    Usuario usuarios[MAX_USUARIOS];
    Sesion sesion;
    int total_grupos = 0;
    int total_usuarios = 0;
    int opcion = -1;
    int id_usuario, pin;

    sesion.autenticado = 0;

    while (opcion != 0) {
        mostrar_menu_principal();
        scanf("%d", &opcion);

        if (opcion >= 1 && opcion <= 3) {
            printf("ID / Registro: ");
            scanf("%d", &id_usuario);
            printf("PIN: ");
            scanf("%d", &pin);

            if (iniciar_sesion(usuarios, total_usuarios, id_usuario, pin, &sesion)) {
                validar_permisos_acceso(sesion.id_usuario, opcion);
                if (opcion == ROL_DOCENTE) {
                    menu_docente(grupos, materias, &total_grupos, &sesion, usuarios, total_usuarios);
                } else if (opcion == ROL_COORDINADOR) {
                    menu_coordinador(grupos, materias, total_grupos, &sesion);
                } else if (opcion == ROL_ALUMNO) {
                    menu_alumno(grupos, materias, total_grupos, &sesion);
                }
                cerrar_sesion(&sesion);
            } else {
                printf("[!] Credenciales invalidas.\n");
            }
        } else if (opcion == 4) {
            registrar_nuevo_usuario(usuarios, &total_usuarios);
        } else if (opcion == 0) {
            printf("Saliendo del sistema...\n");
        } else {
            printf("[!] Opcion no valida.\n");
        }
    }

    return 0;
}