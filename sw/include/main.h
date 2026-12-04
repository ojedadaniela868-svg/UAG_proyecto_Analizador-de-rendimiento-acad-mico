#ifndef MAIN_H
#define MAIN_H

#include "modelos.h"
#include "auth.h"
#include "docente.h"
#include "alumno.h"
#include "coordinador.h"

#define MAX_GRUPOS 15

void mostrar_menu_principal(void);
void registrar_nuevo_usuario(Usuario usuarios[], int *total_usuarios);
int seleccionar_grupo(Grupo grupos[], int total_grupos, const char *titulo);
int seleccionar_grupo_docente(Grupo grupos[], int total_grupos, int id_docente, const char *titulo);
int seleccionar_grupo_alumno(Grupo grupos[], int total_grupos, int reg_alumno, int id_docente, const char *titulo);
void crear_grupo_materia(Grupo grupos[], Materia materias[], int *total_grupos, Sesion *sesion);
void registrar_estudiante_grupo(Grupo grupos[], int total_grupos, const Usuario usuarios[], int total_usuarios, int id_docente);
void agregar_actividad_alumno(Grupo grupos[], int total_grupos, int id_docente);
void modificar_nota_alumno(Grupo grupos[], int total_grupos, int id_docente);
void menu_docente(Grupo grupos[], Materia materias[], int *total_grupos, Sesion *sesion, const Usuario usuarios[], int total_usuarios);
void menu_coordinador(Grupo grupos[], Materia materias[], int total_grupos, Sesion *sesion);
void menu_alumno(Grupo grupos[], Materia materias[], int total_grupos, Sesion *sesion);

#endif