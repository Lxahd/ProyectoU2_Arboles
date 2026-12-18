#ifndef INTERFAZ_H
#define INTERFAZ_H

#include <raylib.h>
#include <raygui.h>
#include <cstdlib>
#include <cctype>
#include "Arbol.h"

#define ANCHO_VENTANA 1300
#define ALTO_VENTANA 600
#define MAX_NODOS_ARBOL 31
#define MAX_NIVEL_ARBOL 4

enum ModoPanelInfo {
    INFO_GENERAL = 0,
    INFO_INSERTANDO,
    INFO_INSERTADO,
    INFO_VALOR_EXISTE,
    INFO_BUSCANDO,
    INFO_ELIMINANDO,
    INFO_ELIMINADO,
    INFO_NO_ENCONTRADO_ELIMINAR,
    INFO_ENCONTRADO_BUSCAR,
    INFO_NO_ENCONTRADO_BUSCAR,
    INFO_RECORRIDO,
    INFO_ESTADO_ARBOL
};

struct PasoComparacion {
    Nodo* nodo;
    int direccion; // -1 = izquierda, 1 = derecha, 0 = igual/objetivo
};

bool esSoloNumeros(const char* texto) {
    if (texto == nullptr || texto[0] == '\0') return false;
    for (int i = 0; texto[i] != '\0'; i++) {
        if (!isdigit((unsigned char)texto[i])) {
            return false;
        }
    }
    return true;
}

bool DibujarRadioButton(Rectangle bounds, const char *text, bool active) {
    if (CheckCollisionPointRec(GetMousePosition(), bounds) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        active = true;
    }

    float radio = bounds.height / 2.0f;
    Vector2 centro = { bounds.x + radio, bounds.y + radio };

    DrawCircleLines((int)centro.x, (int)centro.y, radio, active ? DARKBLUE : GRAY);
    if (active) {
        DrawCircle((int)centro.x, (int)centro.y, radio * 0.55f, SKYBLUE);
    }

    DrawText(text, (int)(bounds.x + bounds.height + 8), (int)(bounds.y + (bounds.height - 15) / 2), 15, DARKGRAY);
    return active;
}

float calcularAltoPanel(int cantidadFilas, float margenSup, float margenInf, float altoFila, float espacioFila) {
    if (cantidadFilas <= 0) {
        return margenSup + margenInf;
    }
    return margenSup + (cantidadFilas * altoFila) + ((cantidadFilas - 1) * espacioFila) + margenInf;
}

float filaY(float yPanel, int indiceFila, float margenSup, float altoFila, float espacioFila) {
    return yPanel + margenSup + indiceFila * (altoFila + espacioFila);
}

void construirRutaComparacion(Nodo* raiz, int clave, PasoComparacion pasos[], int& totalPasos, int maxPasos) {
    totalPasos = 0;
    Nodo* actual = raiz;

    while (actual != nullptr && totalPasos < maxPasos) {
        if (clave < actual->valor) {
            pasos[totalPasos++] = { actual, -1 };
            actual = actual->izquierdo;
        } else if (clave > actual->valor) {
            pasos[totalPasos++] = { actual, 1 };
            actual = actual->derecho;
        } else {
            pasos[totalPasos++] = { actual, 0 };
            break;
        }
    }
}

void dibujarPanelConTitulo(Rectangle rec, const char* titulo, Color fondo, Color borde, Color colorTextoTitulo) {
    DrawRectangleRec(rec, fondo);

    // Borde superior dividido para dejar hueco al titulo como en GuiGroupBox
    const char* texto = (titulo != nullptr) ? titulo : "";
    int tamFuente = 15;
    int posXTexto = (int)rec.x + 10;
    int posYTexto = (int)rec.y - 7;
    int anchoTexto = (texto[0] != '\0') ? MeasureText(texto, tamFuente) : 0;

    float yTop = rec.y;
    float xLeft = rec.x;
    float xRight = rec.x + rec.width;
    float yBottom = rec.y + rec.height;

    // Borde izquierdo, derecho e inferior
    DrawLine((int)xLeft, (int)yTop, (int)xLeft, (int)yBottom, borde);
    DrawLine((int)xRight, (int)yTop, (int)xRight, (int)yBottom, borde);
    DrawLine((int)xLeft, (int)yBottom, (int)xRight, (int)yBottom, borde);

    if (anchoTexto > 0) {
        float inicioHueco = (float)(posXTexto - 4);
        float finHueco = (float)(posXTexto + anchoTexto + 4);
        if (inicioHueco > xLeft) {
            DrawLine((int)xLeft, (int)yTop, (int)inicioHueco, (int)yTop, borde);
        }
        if (finHueco < xRight) {
            DrawLine((int)finHueco, (int)yTop, (int)xRight, (int)yTop, borde);
        }
        DrawText(texto, posXTexto, posYTexto, tamFuente, colorTextoTitulo);
    } else {
        DrawLine((int)xLeft, (int)yTop, (int)xRight, (int)yTop, borde);
    }
}

void dibujarCuadroValorInfo(Rectangle rec, int valor, Color relleno, Color borde, int tamFuente = 24) {
    DrawRectangleRec(rec, relleno);
    DrawRectangleLinesEx(rec, 2.0f, borde);

    const char* txt = TextFormat("%d", valor);
    int anchoTxt = MeasureText(txt, tamFuente);
    DrawText(txt,
        (int)(rec.x + (rec.width - anchoTxt) * 0.5f),
        (int)(rec.y + (rec.height - tamFuente) * 0.5f),
        tamFuente, BLACK);
}

void dibujarAnimacionComparacionPanel(
    Rectangle panelInfo,
    int valorObjetivo,
    Nodo* nodoActual,
    int direccion,
    float tiempoEnPaso,
    float tiempoAparicionDerecho,
    float tiempoAparicionComparacion,
    float tiempoAparicionDireccion
) {
    float xBase = panelInfo.x + 12.0f;
    float anchoUtil = panelInfo.width - 24.0f;
    float centroYPanel = panelInfo.y + panelInfo.height * 0.5f;

    float tamCuadro = 54.0f;
    int tamFuenteCuadro = 24;
    float altoCajaDir = 34.0f;
    float espacioDir = 12.0f;
    bool tieneDir = (nodoActual != nullptr && (direccion == -1 || direccion == 1));
    float altoBloque = tieneDir ? (tamCuadro + espacioDir + altoCajaDir) : tamCuadro;

    float yBase = centroYPanel - altoBloque * 0.5f;
    if (yBase < panelInfo.y + 10.0f) yBase = panelInfo.y + 10.0f;

    // 1. Cuadro del valor objetivo a la izquierda
    Rectangle cuadroObjetivo = { xBase, yBase, tamCuadro, tamCuadro };
    dibujarCuadroValorInfo(cuadroObjetivo, valorObjetivo, SKYBLUE, DARKBLUE, tamFuenteCuadro);

    if (nodoActual != nullptr) {
        bool mostrarDerecho = (tiempoEnPaso >= tiempoAparicionDerecho);
        bool mostrarComparacion = (tiempoEnPaso >= tiempoAparicionComparacion);
        bool mostrarDireccion = (tiempoEnPaso >= tiempoAparicionDireccion);

        Rectangle cuadroComparado = {
            panelInfo.x + panelInfo.width - 12.0f - tamCuadro,
            yBase,
            tamCuadro,
            tamCuadro
        };

        // 2. Cuadro del nodo con el que se compara a la derecha
        if (mostrarDerecho) {
            dibujarCuadroValorInfo(cuadroComparado, nodoActual->valor, Fade(GOLD, 0.35f), DARKBLUE, tamFuenteCuadro);
        }

        // 3. Texto de comparacion entre ambos cuadros
        if (mostrarComparacion) {
            const char* compTxt = "Igual a";
            if (valorObjetivo < nodoActual->valor) compTxt = "Menor que";
            else if (valorObjetivo > nodoActual->valor) compTxt = "Mayor que";

            float xComp = cuadroObjetivo.x + cuadroObjetivo.width + 8.0f;
            float anchoComp = cuadroComparado.x - xComp - 8.0f;
            if (anchoComp < 40.0f) anchoComp = 40.0f;

            int tamComp = 18;
            int anchoTxtComp = MeasureText(compTxt, tamComp);
            DrawText(compTxt,
                (int)(xComp + (anchoComp - anchoTxtComp) * 0.5f),
                (int)(cuadroObjetivo.y + (tamCuadro - tamComp) * 0.5f),
                tamComp, BLACK);
        }

        // 4. Cuadro de hacia donde va (Izquierda / Derecha)
        if (mostrarDireccion && tieneDir) {
            const char* dirTxt = (direccion == -1) ? "Izquierda" : "Derecha";
            Color colorBase = (direccion == -1) ? RED : BLUE;
            Color rellenoDir = Fade(colorBase, 0.18f);
            Color bordeDir = (direccion == -1) ? RED : DARKBLUE;
            Color textoDir = (direccion == -1) ? RED : DARKBLUE;

            Rectangle cajaDir = { xBase, cuadroObjetivo.y + tamCuadro + espacioDir, anchoUtil, altoCajaDir };
            DrawRectangleRec(cajaDir, rellenoDir);
            DrawRectangleLinesEx(cajaDir, 2.0f, bordeDir);

            int tamDir = 18;
            int anchoDir = MeasureText(dirTxt, tamDir);
            DrawText(dirTxt,
                (int)(cajaDir.x + (cajaDir.width - anchoDir) * 0.5f),
                (int)(cajaDir.y + (cajaDir.height - tamDir) * 0.5f),
                tamDir, textoDir);
        }
    }
}

void dibujarAnimacionBusquedaPanel(
    Rectangle panelInfo,
    int valorBuscado,
    Nodo* nodoActual,
    float tiempoEnPaso,
    float tiempoAparicionResultado
) {
    if (nodoActual == nullptr) return;

    float xBase = panelInfo.x + 12.0f;
    float anchoUtil = panelInfo.width - 24.0f;
    float centroYPanel = panelInfo.y + panelInfo.height * 0.5f;

    float tamCuadro = 54.0f;
    int tamFuenteCuadro = 24;
    float altoCajaRes = 34.0f;
    float espacioRes = 12.0f;
    float altoBloque = tamCuadro + espacioRes + altoCajaRes;

    float yBase = centroYPanel - altoBloque * 0.5f;
    if (yBase < panelInfo.y + 10.0f) yBase = panelInfo.y + 10.0f;

    // 1. Cuadros izquierdo (valor buscado) y derecho (nodo actual) + "es igual a" al mismo tiempo
    Rectangle cuadroBuscado = { xBase, yBase, tamCuadro, tamCuadro };
    Rectangle cuadroNodo = {
        panelInfo.x + panelInfo.width - 12.0f - tamCuadro,
        yBase,
        tamCuadro,
        tamCuadro
    };

    dibujarCuadroValorInfo(cuadroBuscado, valorBuscado, SKYBLUE, DARKBLUE, tamFuenteCuadro);
    dibujarCuadroValorInfo(cuadroNodo, nodoActual->valor, Fade(GOLD, 0.35f), DARKBLUE, tamFuenteCuadro);

    const char* compTxt = "es igual a";
    float xComp = cuadroBuscado.x + cuadroBuscado.width + 8.0f;
    float anchoComp = cuadroNodo.x - xComp - 8.0f;
    if (anchoComp < 40.0f) anchoComp = 40.0f;

    int tamComp = 17;
    int anchoTxtComp = MeasureText(compTxt, tamComp);
    DrawText(compTxt,
        (int)(xComp + (anchoComp - anchoTxtComp) * 0.5f),
        (int)(cuadroBuscado.y + (tamCuadro - tamComp) * 0.5f),
        tamComp, BLACK);

    // 2. Cuadro de mensaje ("Si" en verde o "No" en rojo) dibujado despues
    if (tiempoEnPaso >= tiempoAparicionResultado) {
        bool coincide = (valorBuscado == nodoActual->valor);
        const char* resTxt = coincide ? "Si" : "No";
        Color colorBase = coincide ? DARKGREEN : RED;
        Color rellenoRes = Fade(coincide ? GREEN : RED, 0.18f);

        Rectangle cajaRes = { xBase, cuadroBuscado.y + tamCuadro + espacioRes, anchoUtil, altoCajaRes };
        DrawRectangleRec(cajaRes, rellenoRes);
        DrawRectangleLinesEx(cajaRes, 2.0f, colorBase);

        int tamRes = 18;
        int anchoRes = MeasureText(resTxt, tamRes);
        DrawText(resTxt,
            (int)(cajaRes.x + (cajaRes.width - anchoRes) * 0.5f),
            (int)(cajaRes.y + (cajaRes.height - tamRes) * 0.5f),
            tamRes, colorBase);
    }
}

void dibujarTextoAjustadoPanel(Rectangle panelInfo, const char* texto, Color colorTexto) {
    if (texto == nullptr || texto[0] == '\0') return;

    float xBase = panelInfo.x + 12.0f;
    float anchoMax = panelInfo.width - 24.0f;
    if (anchoMax < 40.0f) anchoMax = 40.0f;

    const int maxLineas = 6;
    char lineas[maxLineas][128];
    int tamFuente = 26;
    int numLineas = 0;

    while (tamFuente >= 18) {
        numLineas = 0;
        lineas[0][0] = '\0';
        bool cabeTodo = true;

        const char* cursor = texto;
        while (*cursor != '\0') {
            while (*cursor == ' ') cursor++;
            if (*cursor == '\0') break;

            char palabra[64];
            int lenPalabra = 0;
            while (*cursor != '\0' && *cursor != ' ' && lenPalabra < 63) {
                palabra[lenPalabra++] = *cursor++;
            }
            palabra[lenPalabra] = '\0';

            if (MeasureText(palabra, tamFuente) > (int)anchoMax) {
                cabeTodo = false;
                break;
            }

            char candidata[128];
            if (lineas[numLineas][0] == '\0') {
                TextCopy(candidata, palabra);
            } else {
                TextCopy(candidata, TextFormat("%s %s", lineas[numLineas], palabra));
            }

            if (MeasureText(candidata, tamFuente) <= (int)anchoMax) {
                TextCopy(lineas[numLineas], candidata);
            } else {
                numLineas++;
                if (numLineas >= maxLineas) {
                    cabeTodo = false;
                    break;
                }
                TextCopy(lineas[numLineas], palabra);
            }
        }

        if (*cursor == '\0' && lineas[numLineas][0] != '\0') {
            numLineas++;
        }

        float altoLinea = (float)tamFuente + 6.0f;
        float altoTotal = (numLineas > 0) ? (numLineas * altoLinea - 6.0f) : 0.0f;

        if (cabeTodo && numLineas > 0 && altoTotal <= (panelInfo.height - 20.0f)) {
            break;
        }
        tamFuente--;
    }

    if (tamFuente < 18) tamFuente = 18;
    if (numLineas <= 0) {
        TextCopy(lineas[0], texto);
        numLineas = 1;
    }

    float altoLinea = (float)tamFuente + 6.0f;
    float altoTotal = numLineas * altoLinea - 6.0f;
    float yBase = panelInfo.y + (panelInfo.height - altoTotal) * 0.5f;
    if (yBase < panelInfo.y + 10.0f) yBase = panelInfo.y + 10.0f;

    for (int i = 0; i < numLineas; i++) {
        DrawText(lineas[i], (int)xBase, (int)(yBase + i * altoLinea), tamFuente, colorTexto);
    }
}

void dibujarEstadoArbolPanel(Rectangle panelInfo, int totalNodos, int nivelMaximo) {
    if (totalNodos <= 0 || nivelMaximo < 0) {
        dibujarTextoAjustadoPanel(panelInfo, "No hay nodos para mostrar", DARKGRAY);
        return;
    }

    float xBase = panelInfo.x + 12.0f;
    int tamTitulo = 18;
    int tamLinea = 17;
    float espacio = 8.0f;
    float altoBloque = (float)tamTitulo + espacio + (float)tamLinea + espacio + (float)tamLinea;
    float yBase = panelInfo.y + (panelInfo.height - altoBloque) * 0.5f;
    if (yBase < panelInfo.y + 10.0f) yBase = panelInfo.y + 10.0f;

    DrawText("Estado del arbol:", (int)xBase, (int)yBase, tamTitulo, DARKBLUE);
    DrawText(TextFormat("Nodos totales: %d", totalNodos), (int)xBase, (int)(yBase + tamTitulo + espacio), tamLinea, BLACK);
    DrawText(TextFormat("Niveles: 0 a %d", nivelMaximo), (int)xBase, (int)(yBase + tamTitulo + espacio + tamLinea + espacio), tamLinea, BLACK);
}

void dibujarContenidoPanelInformacion(
    Rectangle panelInfo,
    ModoPanelInfo modo,
    const char* mensajeGeneral,
    int valorObjetivo,
    Nodo* nodoActual,
    int direccion,
    float tiempoEnPaso,
    float tiempoAparicionDerecho,
    float tiempoAparicionComparacion,
    float tiempoAparicionDireccion,
    float tiempoAparicionResultadoBusqueda,
    int totalNodosArbol,
    int nivelMaximoArbol
) {
    float xBase = panelInfo.x + 12.0f;
    float anchoUtil = panelInfo.width - 24.0f;
    float centroYPanel = panelInfo.y + panelInfo.height * 0.5f;

    if (modo == INFO_INSERTANDO || modo == INFO_ELIMINANDO) {
        dibujarAnimacionComparacionPanel(
            panelInfo,
            valorObjetivo,
            nodoActual,
            direccion,
            tiempoEnPaso,
            tiempoAparicionDerecho,
            tiempoAparicionComparacion,
            tiempoAparicionDireccion
        );
        return;
    }

    if (modo == INFO_INSERTADO) {
        bool tieneSub = (mensajeGeneral[0] != '\0');
        float altoBloque = tieneSub ? 50.0f : 20.0f;
        float yBase = centroYPanel - altoBloque * 0.5f;
        if (yBase < panelInfo.y + 10.0f) yBase = panelInfo.y + 10.0f;

        DrawText(TextFormat("Nodo %d insertado", valorObjetivo), (int)xBase, (int)yBase, 20, DARKBLUE);
        if (tieneSub) {
            DrawText(mensajeGeneral, (int)xBase, (int)(yBase + 30.0f), 15, DARKGRAY);
        }
        return;
    }

    if (modo == INFO_VALOR_EXISTE) {
        dibujarTextoAjustadoPanel(
            panelInfo,
            TextFormat("El valor %d ya existe", valorObjetivo),
            BLACK
        );
        return;
    }

    if (modo == INFO_BUSCANDO && nodoActual != nullptr) {
        dibujarAnimacionBusquedaPanel(
            panelInfo,
            valorObjetivo,
            nodoActual,
            tiempoEnPaso,
            tiempoAparicionResultadoBusqueda
        );
        return;
    }

    if (modo == INFO_ELIMINADO) {
        bool tieneSub = (mensajeGeneral[0] != '\0');
        float altoBloque = tieneSub ? 50.0f : 20.0f;
        float yBase = centroYPanel - altoBloque * 0.5f;
        if (yBase < panelInfo.y + 10.0f) yBase = panelInfo.y + 10.0f;

        DrawText(TextFormat("Nodo %d eliminado", valorObjetivo), (int)xBase, (int)yBase, 20, RED);
        if (tieneSub) {
            DrawText(mensajeGeneral, (int)xBase, (int)(yBase + 30.0f), 15, DARKGRAY);
        }
        return;
    }

    if (modo == INFO_NO_ENCONTRADO_ELIMINAR) {
        dibujarTextoAjustadoPanel(panelInfo, "Valor no encontrado", RED);
        return;
    }

    if (modo == INFO_ENCONTRADO_BUSCAR) {
        dibujarTextoAjustadoPanel(panelInfo, "Valor encontrado", DARKGREEN);
        return;
    }

    if (modo == INFO_NO_ENCONTRADO_BUSCAR) {
        dibujarTextoAjustadoPanel(panelInfo, "Valor no encontrado", RED);
        return;
    }

    if (modo == INFO_RECORRIDO) {
        dibujarTextoAjustadoPanel(panelInfo, mensajeGeneral, BLACK);
        return;
    }

    if (modo == INFO_ESTADO_ARBOL) {
        dibujarEstadoArbolPanel(panelInfo, totalNodosArbol, nivelMaximoArbol);
        return;
    }

    // Modo general / resultados / recorridos (centrado verticalmente)
    float altoTexto = 20.0f;
    float yTexto = centroYPanel - altoTexto * 0.5f;
    if (yTexto < panelInfo.y + 10.0f) yTexto = panelInfo.y + 10.0f;
    Rectangle recTexto = { xBase, yTexto, anchoUtil, altoTexto };
    GuiLabel(recTexto, mensajeGeneral);
}

void dibujarRecuadroRecorrido(
    Nodo* nodos[],
    int total,
    int tipoRecorrido,
    int indiceActivo,
    bool animando,
    bool& visible,
    float anchoSidebar,
    float anchoPanelArbol,
    float& scrollX,
    bool& arrastrandoScroll,
    float& offsetArrastre
) {
    if (!visible) return;

    float margen = 20.0f;
    float altoCaja = 88.0f;
    Rectangle caja = {
        anchoSidebar + margen,
        (float)GetScreenHeight() - (altoCaja + 15.0f),
        anchoPanelArbol - (margen * 2.0f),
        altoCaja
    };

    DrawRectangleRec(caja, Fade(SKYBLUE, 0.22f));
    DrawRectangleLinesEx(caja, 2.0f, DARKBLUE);

    const char* titulo = "Preorden (RID):";
    if (tipoRecorrido == 1) titulo = "Inorden (IRD):";
    else if (tipoRecorrido == 2) titulo = "Postorden (IDR):";

    DrawText(titulo, (int)caja.x + 15, (int)caja.y + 10, 18, DARKBLUE);

    if (GuiButton((Rectangle){ caja.x + caja.width - 32, caja.y + 8, 24, 24 }, "X")) {
        visible = false;
        arrastrandoScroll = false;
        return;
    }

    if (total == 0) {
        DrawText("El arbol esta vacio.", (int)caja.x + 15, (int)caja.y + 38, 18, DARKGRAY);
        return;
    }

    int cantidadAMostrar = animando ? (indiceActivo + 1) : total;
    if (cantidadAMostrar > total) cantidadAMostrar = total;

    float paddingX = 15.0f;
    Rectangle areaTexto = {
        caja.x + paddingX,
        caja.y + 34.0f,
        caja.width - (paddingX * 2.0f),
        32.0f
    };

    int anchoFlecha = MeasureText("->", 16);
    float anchoTotalContenido = 0.0f;
    for (int i = 0; i < cantidadAMostrar; i++) {
        const char* numTxt = TextFormat("%d", nodos[i]->valor);
        anchoTotalContenido += (float)MeasureText(numTxt, 20) + 6.0f;
        if (i < cantidadAMostrar - 1) {
            anchoTotalContenido += (float)anchoFlecha + 6.0f;
        }
    }
    anchoTotalContenido += 12.0f;

    float maxScroll = anchoTotalContenido - areaTexto.width;
    if (maxScroll < 0.0f) maxScroll = 0.0f;

    if (animando && maxScroll > 0.0f) {
        scrollX = maxScroll;
    }

    Vector2 mouse = GetMousePosition();
    if (maxScroll > 0.0f && CheckCollisionPointRec(mouse, caja)) {
        float wheel = GetMouseWheelMove();
        if (wheel != 0.0f) {
            scrollX -= wheel * 45.0f;
        }
    }

    if (scrollX < 0.0f) scrollX = 0.0f;
    if (scrollX > maxScroll) scrollX = maxScroll;

    BeginScissorMode((int)areaTexto.x, (int)areaTexto.y, (int)areaTexto.width, (int)areaTexto.height);

    int posX = (int)(areaTexto.x - scrollX);
    int posY = (int)(areaTexto.y + 4.0f);

    for (int i = 0; i < cantidadAMostrar; i++) {
        const char* numTxt = TextFormat("%d", nodos[i]->valor);
        int anchoNum = MeasureText(numTxt, 20);

        if (animando && i == indiceActivo) {
            DrawRectangle(posX - 4, posY - 2, anchoNum + 8, 24, GOLD);
            DrawRectangleLines(posX - 4, posY - 2, anchoNum + 8, 24, ORANGE);
        }

        DrawText(numTxt, posX, posY, 20, BLACK);
        posX += anchoNum + 6;

        if (i < cantidadAMostrar - 1) {
            DrawText("->", posX, posY + 2, 16, GRAY);
            posX += anchoFlecha + 6;
        }
    }

    EndScissorMode();

    if (maxScroll > 0.0f) {
        Rectangle track = {
            caja.x + paddingX,
            caja.y + caja.height - 16.0f,
            caja.width - (paddingX * 2.0f),
            10.0f
        };

        float proporcion = areaTexto.width / anchoTotalContenido;
        float thumbW = track.width * proporcion;
        if (thumbW < 36.0f) thumbW = 36.0f;

        float rangoThumb = track.width - thumbW;
        float thumbX = track.x + (scrollX / maxScroll) * rangoThumb;
        Rectangle thumb = { thumbX, track.y, thumbW, track.height };

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (CheckCollisionPointRec(mouse, thumb)) {
                arrastrandoScroll = true;
                offsetArrastre = mouse.x - thumb.x;
            } else if (CheckCollisionPointRec(mouse, track)) {
                float nuevoThumbX = mouse.x - (thumbW * 0.5f);
                if (nuevoThumbX < track.x) nuevoThumbX = track.x;
                if (nuevoThumbX > track.x + rangoThumb) nuevoThumbX = track.x + rangoThumb;
                scrollX = ((nuevoThumbX - track.x) / rangoThumb) * maxScroll;
                arrastrandoScroll = true;
                offsetArrastre = thumbW * 0.5f;
            }
        }

        if (arrastrandoScroll) {
            if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
                float nuevoThumbX = mouse.x - offsetArrastre;
                if (nuevoThumbX < track.x) nuevoThumbX = track.x;
                if (nuevoThumbX > track.x + rangoThumb) nuevoThumbX = track.x + rangoThumb;
                scrollX = ((nuevoThumbX - track.x) / rangoThumb) * maxScroll;
            } else {
                arrastrandoScroll = false;
            }
        }

        DrawRectangleRounded(track, 0.5f, 6, Fade(GRAY, 0.35f));
        Color colorThumb = (arrastrandoScroll || CheckCollisionPointRec(mouse, thumb)) ? DARKBLUE : Fade(BLUE, 0.75f);
        DrawRectangleRounded(thumb, 0.5f, 6, colorThumb);
    } else {
        arrastrandoScroll = false;
    }
}

void mostrarInterfaz() {
    char textoInsertar[95] = "Insertar nodo...";
    bool insertarEditMode = false;
    bool insertarPlaceholder = true;

    char textoEliminar[95] = "Eliminar nodo...";
    bool eliminarEditMode = false;
    bool eliminarPlaceholder = true;

    char textoBuscar[95] = "Buscar valor...";
    bool buscarEditMode = false;
    bool buscarPlaceholder = true;

    bool busqProfundidad = false;
    int tipoRecorrido = 0;

    Nodo* raiz = nullptr;
    char mensajeInfo[128] = "No hay nodos para mostrar";
    ModoPanelInfo modoInfo = INFO_GENERAL;
    int valorObjetivoInfo = 0;
    bool mostrarFactoresEquilibrio = false;

    // Temporizador para mostrar el estado del arbol 2.5s despues de una accion
    bool esperarEstadoArbol = false;
    float timerEstadoArbol = 0.0f;
    const float duracionEstadoArbol = 2.5f;

    // Ventana emergente de limitaciones (0 en adelante / 31 nodos / 4 niveles)
    bool mostrarPopupLimite = false;
    char mensajePopupLimite[160] = "";

    // Tiempos escalonados compartidos para comparacion en panel y movimiento del cuadro guia
    float tiempoAparicionDerecho = 0.0f;
    float tiempoAparicionComparacion = 0.55f;
    float tiempoAparicionDireccion = 1.10f;
    float duracionComparacionPaso = 1.65f;
    float duracionMovimientoGuia = 0.45f;

    // Estados independientes para insercion
    bool animandoInsercion = false;
    int valorAInsertar = 0;
    PasoComparacion pasosInsercion[128];
    int totalPasosInsercion = 0;
    int pasoActualInsercion = 0;
    float timerComparacionInsercion = 0.0f;
    bool moviendoGuiaInsercion = false;
    float timerMovimientoGuiaInsercion = 0.0f;

    bool creandoNodoInsercion = false;
    float timerCreacionLinea = 0.0f;
    float duracionCreacionLinea = 0.45f;
    float timerCreacionNodo = 0.0f;
    float duracionCreacionNodo = 0.45f;
    float creacionOrigenX = 0.0f;
    float creacionOrigenY = 0.0f;
    float creacionDestinoX = 0.0f;
    float creacionDestinoY = 0.0f;
    bool creacionEsRaizVacia = false;

    bool esperandoBalanceoInsercion = false;
    float timerBalanceoInsercion = 0.0f;
    float duracionEsperaBalanceoInsercion = 0.85f;

    // Estados para ventana emergente y animacion de eliminacion
    bool mostrarPopupEliminar = false;
    int valorAEliminar = 0;
    bool usarPredecesor = true; // true = mayor de los menores, false = menor de los mayores
    bool eliminacionEncontrada = false;

    bool animandoBusquedaElim = false;
    PasoComparacion pasosEliminacion[128];
    int totalPasosEliminacion = 0;
    int pasoActualEliminacion = 0;
    float timerComparacionElim = 0.0f;
    bool moviendoGuiaElim = false;
    float timerMovimientoGuiaElim = 0.0f;

    int faseAnimEliminar = 0;
    float timerAnimEliminar = 0.0f;
    Nodo* nodoObjetivoAnim = nullptr;
    Nodo* nodoReemplazoAnim = nullptr;

    bool esperandoBalanceoEliminacion = false;
    float timerBalanceoEliminacion = 0.0f;
    float duracionEsperaBalanceoEliminacion = 0.85f;

    // Estados independientes para la animacion de busqueda
    Nodo* rutaBusqueda[256];
    int totalPasosBusqueda = 0;
    int pasoActualBusqueda = 0;
    float timerComparacionBusqueda = 0.0f;
    float tiempoAparicionResultadoBusqueda = 0.85f;
    float duracionPasoBusqueda = 1.50f;
    bool moviendoGuiaBusqueda = false;
    float timerMovimientoGuiaBusqueda = 0.0f;
    bool animandoBusqueda = false;
    bool busquedaEncontrada = false;
    bool mostrarTodosRojosBusqueda = false;
    int valorBuscado = 0;
    Nodo* nodoVisitandoAnim = nullptr;
    Nodo* nodoEncontradoAnim = nullptr;

    // Variables de estado para el recorrido, su recuadro y el scrollbar
    Nodo* nodosRecorrido[256];
    int totalRecorrido = 0;
    int tipoRecorridoMostrado = 0;
    bool mostrarRecuadro = false;
    bool animandoRecorrido = false;
    int indiceAnimRecorrido = 0;
    float timerRecorrido = 0.0f;
    float scrollRecorridoX = 0.0f;
    bool arrastrandoScrollRecorrido = false;
    float offsetArrastreScroll = 0.0f;

    // Parametros de diseno de paneles
    float anchoSidebar = 350.0f;
    float panelX = 10.0f;
    float panelAncho = 330.0f;
    float margenSup = 20.0f;
    float margenInf = 10.0f;
    float altoFila = 28.0f;
    float espacioFila = 6.0f;
    float separacionPaneles = 10.0f;

    int filasOperaciones = 2; // Insertar, Eliminar
    int filasBusqueda = 3;    // Caja+boton, Profundidad, Anchura
    int filasRecorridos = 3;  // Preorden, Inorden, Postorden

    InitWindow(ANCHO_VENTANA, ALTO_VENTANA, "Arbol Binario");
    SetTargetFPS(60);
    GuiSetStyle(DEFAULT, TEXT_SIZE, 15);

    int fondoOriginal = GuiGetStyle(DEFAULT, BACKGROUND_COLOR);
    int bordeOriginal = GuiGetStyle(DEFAULT, BORDER_COLOR_NORMAL);
    int lineaOriginal = GuiGetStyle(DEFAULT, LINE_COLOR);

    while (!WindowShouldClose()) {
        float altoVentanaActual = (float)GetScreenHeight();

        float yOperaciones = 10.0f;
        float altoOperaciones = calcularAltoPanel(filasOperaciones, margenSup, margenInf, altoFila, espacioFila);

        float yBusqueda = yOperaciones + altoOperaciones + separacionPaneles;
        float altoBusqueda = calcularAltoPanel(filasBusqueda, margenSup, margenInf, altoFila, espacioFila);

        float yRecorridos = yBusqueda + altoBusqueda + separacionPaneles;
        float altoRecorridos = calcularAltoPanel(filasRecorridos, margenSup, margenInf, altoFila, espacioFila);

        // Tercer panel: ocupa el espacio sobrante en alto hasta el borde inferior (con margen de 10px)
        float yInformacion = yRecorridos + altoRecorridos + separacionPaneles;
        float altoInformacion = altoVentanaActual - yInformacion - 10.0f;
        if (altoInformacion < 40.0f) altoInformacion = 40.0f;

        // Centro exacto del segundo panel (panel derecho)
        float anchoPanelArbol = GetScreenWidth() - anchoSidebar;
        float centroArbolX = anchoSidebar + anchoPanelArbol * 0.5f;

        int h = altura(raiz);
        float sepY = (h > 4) ? 68.0f : 85.0f;

        float altoDisponibleArbol = GetScreenHeight() - 105.0f;

        float inicioArbolY = (altoDisponibleArbol * 0.45f) - (h * sepY * 0.5f);
        if (inicioArbolY < 45.0f) inicioArbolY = 45.0f;

        float sepXInicial = 0.0f;
        if (h > 0) {
            float radioMaxArbol = (anchoPanelArbol * 0.5f) - 40.0f;
            float factorSuma = 2.0f - (1.0f / (float)(1 << (h - 1)));
            float sepMaximaSegura = radioMaxArbol / factorSuma;

            float espacioMinHojas = 58.0f;
            float sepIdeal = espacioMinHojas * (float)(1 << (h - 1));

            sepXInicial = (sepIdeal < sepMaximaSegura) ? sepIdeal : sepMaximaSegura;
        }

        // --- ACTUALIZACION DE ANIMACION DE INSERCION (TIEMPOS INDEPENDIENTES) ---
        if (animandoInsercion && pasoActualInsercion < totalPasosInsercion) {
            if (!moviendoGuiaInsercion) {
                timerComparacionInsercion += GetFrameTime();
                if (timerComparacionInsercion >= duracionComparacionPaso) {
                    timerComparacionInsercion = duracionComparacionPaso;

                    bool haySiguienteNodo = (pasoActualInsercion + 1 < totalPasosInsercion) &&
                                            (pasosInsercion[pasoActualInsercion + 1].nodo != nullptr);

                    if (haySiguienteNodo) {
                        moviendoGuiaInsercion = true;
                        timerMovimientoGuiaInsercion = 0.0f;
                    } else {
                        animandoInsercion = false;
                        moviendoGuiaInsercion = false;

                        PasoComparacion ultimoPaso = pasosInsercion[totalPasosInsercion - 1];
                        if (ultimoPaso.direccion != 0 && ultimoPaso.nodo != nullptr) {
                            float sepEnPadre = obtenerSepXEnNodo(raiz, ultimoPaso.nodo, sepXInicial);
                            creacionOrigenX = ultimoPaso.nodo->X;
                            creacionOrigenY = ultimoPaso.nodo->Y;
                            creacionDestinoX = ultimoPaso.nodo->X + (ultimoPaso.direccion * sepEnPadre);
                            creacionDestinoY = ultimoPaso.nodo->Y + sepY;
                            creacionEsRaizVacia = false;
                            creandoNodoInsercion = true;
                            timerCreacionLinea = 0.0f;
                            timerCreacionNodo = 0.0f;
                        } else {
                            valorObjetivoInfo = valorAInsertar;
                            modoInfo = INFO_VALOR_EXISTE;
                            TextCopy(mensajeInfo, TextFormat("El valor %d ya existe", valorAInsertar));
                            esperarEstadoArbol = true;
                            timerEstadoArbol = duracionEstadoArbol;
                        }
                    }
                }
            } else {
                timerMovimientoGuiaInsercion += GetFrameTime();
                if (timerMovimientoGuiaInsercion >= duracionMovimientoGuia) {
                    timerMovimientoGuiaInsercion = 0.0f;
                    moviendoGuiaInsercion = false;
                    pasoActualInsercion++;
                    timerComparacionInsercion = 0.0f;
                }
            }
        }

        // --- ACTUALIZACION DE EXTENSION DE LINEA, CREACION DE NODO Y CALCULO DE FE ---
        if (creandoNodoInsercion) {
            if (timerCreacionLinea < duracionCreacionLinea) {
                timerCreacionLinea += GetFrameTime();
                if (timerCreacionLinea > duracionCreacionLinea) {
                    timerCreacionLinea = duracionCreacionLinea;
                }
            } else {
                timerCreacionNodo += GetFrameTime();
                if (timerCreacionNodo >= duracionCreacionNodo) {
                    creandoNodoInsercion = false;
                    raiz = insertarSinBalancear(raiz, valorAInsertar);
                    mostrarFactoresEquilibrio = true;

                    Nodo* insertado = buscarNodo(raiz, valorAInsertar);
                    if (insertado != nullptr) {
                        insertado->X = creacionDestinoX;
                        insertado->Y = creacionDestinoY;
                        insertado->posicionInicializada = true;
                        insertado->escala = 1.0f;
                        insertado->dibujarPop = false;
                    }

                    valorObjetivoInfo = valorAInsertar;
                    if (tieneDesequilibrio(raiz)) {
                        esperandoBalanceoInsercion = true;
                        timerBalanceoInsercion = duracionEsperaBalanceoInsercion;
                        esperarEstadoArbol = false;
                        modoInfo = INFO_GENERAL;
                        TextCopy(mensajeInfo, "Factor de equilibrio +/-2: balanceando...");
                    } else {
                        esperandoBalanceoInsercion = false;
                        modoInfo = INFO_INSERTADO;
                        TextCopy(mensajeInfo, "Insercion completada");
                        esperarEstadoArbol = true;
                        timerEstadoArbol = duracionEstadoArbol;
                    }
                }
            }
        }

        // --- BALANCEO DE LA PARTE CON FACTOR 2 O -2 TRAS INSERTAR ---
        if (esperandoBalanceoInsercion) {
            timerBalanceoInsercion -= GetFrameTime();
            if (timerBalanceoInsercion <= 0.0f) {
                esperandoBalanceoInsercion = false;
                raiz = balancearTrasInsercion(raiz, valorAInsertar);
                modoInfo = INFO_INSERTADO;
                valorObjetivoInfo = valorAInsertar;
                TextCopy(mensajeInfo, "Balanceo completado");
                esperarEstadoArbol = true;
                timerEstadoArbol = duracionEstadoArbol;
            }
        }

        // --- ACTUALIZACION DE BUSQUEDA PREVIA A ELIMINACION (TIEMPOS INDEPENDIENTES) ---
        if (animandoBusquedaElim && pasoActualEliminacion < totalPasosEliminacion) {
            if (!moviendoGuiaElim) {
                timerComparacionElim += GetFrameTime();
                if (timerComparacionElim >= duracionComparacionPaso) {
                    timerComparacionElim = duracionComparacionPaso;

                    bool haySiguienteNodo = (pasoActualEliminacion + 1 < totalPasosEliminacion) &&
                                            (pasosEliminacion[pasoActualEliminacion + 1].nodo != nullptr);

                    if (haySiguienteNodo) {
                        moviendoGuiaElim = true;
                        timerMovimientoGuiaElim = 0.0f;
                    } else {
                        animandoBusquedaElim = false;
                        moviendoGuiaElim = false;

                        if (!eliminacionEncontrada || nodoObjetivoAnim == nullptr) {
                            valorObjetivoInfo = valorAEliminar;
                            modoInfo = INFO_NO_ENCONTRADO_ELIMINAR;
                            TextCopy(mensajeInfo, TextFormat("El Nodo %d no se encuentra en el arbol", valorAEliminar));
                            nodoObjetivoAnim = nullptr;
                            esperarEstadoArbol = true;
                            timerEstadoArbol = duracionEstadoArbol;
                        } else if (nodoObjetivoAnim->izquierdo != nullptr &&
                                   nodoObjetivoAnim->derecho != nullptr) {
                            mostrarPopupEliminar = true;
                            modoInfo = INFO_GENERAL;
                            TextCopy(mensajeInfo, TextFormat("Nodo %d tiene 2 hijos", valorAEliminar));
                        } else {
                            faseAnimEliminar = 1;
                            timerAnimEliminar = 0.65f;
                            TextCopy(mensajeInfo, TextFormat("Eliminando nodo %d...", valorAEliminar));
                        }
                    }
                }
            } else {
                timerMovimientoGuiaElim += GetFrameTime();
                if (timerMovimientoGuiaElim >= duracionMovimientoGuia) {
                    timerMovimientoGuiaElim = 0.0f;
                    moviendoGuiaElim = false;
                    pasoActualEliminacion++;
                    timerComparacionElim = 0.0f;
                }
            }
        }

        // --- ACTUALIZACION DE ANIMACION DE ELIMINACION ---
        if (faseAnimEliminar > 0) {
            timerAnimEliminar -= GetFrameTime();

            if (faseAnimEliminar == 1 && timerAnimEliminar <= 0.0f) {
                if (nodoObjetivoAnim != nullptr &&
                    nodoObjetivoAnim->izquierdo != nullptr &&
                    nodoObjetivoAnim->derecho != nullptr) {

                    nodoReemplazoAnim = usarPredecesor
                        ? obtenerPredecesor(nodoObjetivoAnim)
                        : obtenerSucesor(nodoObjetivoAnim);

                    modoInfo = INFO_GENERAL;
                    TextCopy(mensajeInfo, usarPredecesor
                        ? TextFormat("Reemplazo (Predecesor): %d", nodoReemplazoAnim->valor)
                        : TextFormat("Reemplazo (Sucesor): %d", nodoReemplazoAnim->valor));

                    faseAnimEliminar = 2;
                    timerAnimEliminar = 0.85f;
                } else {
                    raiz = eliminarSinBalancear(raiz, valorAEliminar, true);
                    mostrarFactoresEquilibrio = true;
                    faseAnimEliminar = 0;
                    nodoObjetivoAnim = nullptr;
                    nodoReemplazoAnim = nullptr;
                    valorObjetivoInfo = valorAEliminar;

                    if (tieneDesequilibrio(raiz)) {
                        esperandoBalanceoEliminacion = true;
                        timerBalanceoEliminacion = duracionEsperaBalanceoEliminacion;
                        esperarEstadoArbol = false;
                        modoInfo = INFO_GENERAL;
                        TextCopy(mensajeInfo, "Factor de equilibrio +/-2: balanceando...");
                    } else {
                        esperandoBalanceoEliminacion = false;
                        modoInfo = INFO_ELIMINADO;
                        TextCopy(mensajeInfo, "Eliminacion completada");
                        esperarEstadoArbol = true;
                        timerEstadoArbol = duracionEstadoArbol;
                    }
                }
            } else if (faseAnimEliminar == 2 && timerAnimEliminar <= 0.0f) {
                raiz = eliminarSinBalancear(raiz, valorAEliminar, usarPredecesor);
                mostrarFactoresEquilibrio = true;
                faseAnimEliminar = 0;
                nodoObjetivoAnim = nullptr;
                nodoReemplazoAnim = nullptr;
                valorObjetivoInfo = valorAEliminar;

                if (tieneDesequilibrio(raiz)) {
                    esperandoBalanceoEliminacion = true;
                    timerBalanceoEliminacion = duracionEsperaBalanceoEliminacion;
                    esperarEstadoArbol = false;
                    modoInfo = INFO_GENERAL;
                    TextCopy(mensajeInfo, "Factor de equilibrio +/-2: balanceando...");
                } else {
                    esperandoBalanceoEliminacion = false;
                    modoInfo = INFO_ELIMINADO;
                    TextCopy(mensajeInfo, usarPredecesor ? "Por Predecesor" : "Por Sucesor");
                    esperarEstadoArbol = true;
                    timerEstadoArbol = duracionEstadoArbol;
                }
            }
        }

        // --- BALANCEO DE LA PARTE CON FACTOR 2 O -2 TRAS ELIMINAR ---
        if (esperandoBalanceoEliminacion) {
            timerBalanceoEliminacion -= GetFrameTime();
            if (timerBalanceoEliminacion <= 0.0f) {
                esperandoBalanceoEliminacion = false;
                raiz = balancearTrasEliminacion(raiz);
                modoInfo = INFO_ELIMINADO;
                valorObjetivoInfo = valorAEliminar;
                TextCopy(mensajeInfo, "Balanceo completado");
                esperarEstadoArbol = true;
                timerEstadoArbol = duracionEstadoArbol;
            }
        }

        // --- ACTUALIZACION DE ANIMACION DE BUSQUEDA (TIEMPOS INDEPENDIENTES) ---
        if (animandoBusqueda && pasoActualBusqueda < totalPasosBusqueda) {
            nodoVisitandoAnim = rutaBusqueda[pasoActualBusqueda];

            if (!moviendoGuiaBusqueda) {
                timerComparacionBusqueda += GetFrameTime();
                if (timerComparacionBusqueda >= duracionPasoBusqueda) {
                    timerComparacionBusqueda = duracionPasoBusqueda;

                    bool coincideActual = (nodoVisitandoAnim != nullptr && nodoVisitandoAnim->valor == valorBuscado);
                    bool haySiguienteNodo = (!coincideActual) && (pasoActualBusqueda + 1 < totalPasosBusqueda);

                    if (haySiguienteNodo) {
                        moviendoGuiaBusqueda = true;
                        timerMovimientoGuiaBusqueda = 0.0f;
                    } else {
                        animandoBusqueda = false;
                        moviendoGuiaBusqueda = false;
                        nodoVisitandoAnim = nullptr;
                        valorObjetivoInfo = valorBuscado;

                        if (busquedaEncontrada && coincideActual) {
                            nodoEncontradoAnim = rutaBusqueda[pasoActualBusqueda];
                            nodoEncontradoAnim->escala = 1.0f;
                            nodoEncontradoAnim->dibujarPop = false;
                            mostrarTodosRojosBusqueda = false;
                            modoInfo = INFO_ENCONTRADO_BUSCAR;
                            TextCopy(mensajeInfo, "Nodo encontrado");
                        } else {
                            nodoEncontradoAnim = nullptr;
                            mostrarTodosRojosBusqueda = true;
                            modoInfo = INFO_NO_ENCONTRADO_BUSCAR;
                            TextCopy(mensajeInfo, TextFormat("El nodo %d no se encuentra en el arbol", valorBuscado));
                        }
                        esperarEstadoArbol = true;
                        timerEstadoArbol = duracionEstadoArbol;
                    }
                }
            } else {
                timerMovimientoGuiaBusqueda += GetFrameTime();
                if (timerMovimientoGuiaBusqueda >= duracionMovimientoGuia) {
                    timerMovimientoGuiaBusqueda = 0.0f;
                    moviendoGuiaBusqueda = false;
                    pasoActualBusqueda++;
                    timerComparacionBusqueda = 0.0f;
                    if (pasoActualBusqueda < totalPasosBusqueda) {
                        nodoVisitandoAnim = rutaBusqueda[pasoActualBusqueda];
                    }
                }
            }
        }

        // --- ACTUALIZACION DE ANIMACION DEL RECORRIDO (SIN BUCLE) ---
        Nodo* nodoResaltadoRecorrido = nullptr;
        float duracionPasoRecorrido = 0.65f;
        if (mostrarRecuadro && animandoRecorrido && totalRecorrido > 0) {
            timerRecorrido += GetFrameTime();
            if (timerRecorrido >= duracionPasoRecorrido) {
                timerRecorrido = 0.0f;
                indiceAnimRecorrido++;
                if (indiceAnimRecorrido >= totalRecorrido) {
                    animandoRecorrido = false;
                    modoInfo = INFO_RECORRIDO;
                    TextCopy(mensajeInfo, "Recorrido finalizado");
                    esperarEstadoArbol = true;
                    timerEstadoArbol = duracionEstadoArbol;
                }
            }
            if (animandoRecorrido) {
                nodoResaltadoRecorrido = nodosRecorrido[indiceAnimRecorrido];
            }
        }

        // --- TEMPORIZADOR DE 2.5s PARA MOSTRAR EL ESTADO DEL ARBOL ---
        if (esperarEstadoArbol) {
            timerEstadoArbol -= GetFrameTime();
            if (timerEstadoArbol <= 0.0f) {
                esperarEstadoArbol = false;
                timerEstadoArbol = 0.0f;
                if (raiz == nullptr) {
                    modoInfo = INFO_GENERAL;
                    TextCopy(mensajeInfo, "No hay nodos para mostrar");
                } else {
                    modoInfo = INFO_ESTADO_ARBOL;
                }
            }
        }

        animacionArbol(raiz, centroArbolX, inicioArbolY, sepXInicial, sepY);

        // --- CONFIGURACION DEL CUADRO GUIA ---
        GuiaComparacion guiaActual = { false, nullptr, nullptr, 0, 0.0f, sepXInicial, sepY };

        if (animandoInsercion && pasoActualInsercion < totalPasosInsercion) {
            guiaActual.activa = true;
            guiaActual.nodoActual = pasosInsercion[pasoActualInsercion].nodo;
            if (moviendoGuiaInsercion && (pasoActualInsercion + 1 < totalPasosInsercion)) {
                guiaActual.nodoDestino = pasosInsercion[pasoActualInsercion + 1].nodo;
                guiaActual.progreso = timerMovimientoGuiaInsercion / duracionMovimientoGuia;
            } else {
                guiaActual.nodoDestino = nullptr;
                guiaActual.progreso = 0.0f;
            }
            guiaActual.direccion = pasosInsercion[pasoActualInsercion].direccion;
            guiaActual.sepX = obtenerSepXEnNodo(raiz, guiaActual.nodoActual, sepXInicial);
            guiaActual.sepY = sepY;
        } else if (animandoBusquedaElim && pasoActualEliminacion < totalPasosEliminacion) {
            guiaActual.activa = true;
            guiaActual.nodoActual = pasosEliminacion[pasoActualEliminacion].nodo;
            if (moviendoGuiaElim && (pasoActualEliminacion + 1 < totalPasosEliminacion)) {
                guiaActual.nodoDestino = pasosEliminacion[pasoActualEliminacion + 1].nodo;
                guiaActual.progreso = timerMovimientoGuiaElim / duracionMovimientoGuia;
            } else {
                guiaActual.nodoDestino = nullptr;
                guiaActual.progreso = 0.0f;
            }
            guiaActual.direccion = pasosEliminacion[pasoActualEliminacion].direccion;
            guiaActual.sepX = obtenerSepXEnNodo(raiz, guiaActual.nodoActual, sepXInicial);
            guiaActual.sepY = sepY;
        } else if (animandoBusqueda && pasoActualBusqueda < totalPasosBusqueda) {
            guiaActual.activa = true;
            guiaActual.nodoActual = rutaBusqueda[pasoActualBusqueda];
            if (moviendoGuiaBusqueda && (pasoActualBusqueda + 1 < totalPasosBusqueda)) {
                guiaActual.nodoDestino = rutaBusqueda[pasoActualBusqueda + 1];
                guiaActual.progreso = timerMovimientoGuiaBusqueda / duracionMovimientoGuia;
            } else {
                guiaActual.nodoDestino = nullptr;
                guiaActual.progreso = 0.0f;
            }
            guiaActual.direccion = 0;
            guiaActual.sepX = obtenerSepXEnNodo(raiz, guiaActual.nodoActual, sepXInicial);
            guiaActual.sepY = sepY;
        } else if (mostrarRecuadro && animandoRecorrido && totalRecorrido > 0 && indiceAnimRecorrido < totalRecorrido) {
            guiaActual.activa = true;
            guiaActual.nodoActual = nodosRecorrido[indiceAnimRecorrido];
            if (indiceAnimRecorrido + 1 < totalRecorrido) {
                guiaActual.nodoDestino = nodosRecorrido[indiceAnimRecorrido + 1];
                guiaActual.progreso = timerRecorrido / duracionPasoRecorrido;
            } else {
                guiaActual.nodoDestino = nullptr;
                guiaActual.progreso = 0.0f;
            }
            guiaActual.direccion = 0;
            guiaActual.sepX = obtenerSepXEnNodo(raiz, guiaActual.nodoActual, sepXInicial);
            guiaActual.sepY = sepY;
        }

        // --- CONFIGURACION DE ANIMACION DE CREACION DE NODO ---
        AnimacionCreacionNodo creacionActual = {
            false,
            valorAInsertar,
            creacionOrigenX,
            creacionOrigenY,
            creacionDestinoX,
            creacionDestinoY,
            0.0f,
            0.0f
        };

        if (creandoNodoInsercion) {
            creacionActual.activa = true;
            creacionActual.progresoLinea = timerCreacionLinea / duracionCreacionLinea;
            creacionActual.progresoNodo = (timerCreacionLinea >= duracionCreacionLinea)
                ? (timerCreacionNodo / duracionCreacionNodo)
                : 0.0f;
        }

        BeginDrawing();
            ClearBackground(RAYWHITE);

            // --- PANELES CONTENEDORES SIN TITULO Y CON BORDE GRIS ---
            int colorBordeGris = ColorToInt(LIGHTGRAY);
            int fondoSidebarGris = ColorToInt(Fade(LIGHTGRAY, 0.2f));
            GuiSetStyle(DEFAULT, BORDER_COLOR_NORMAL, colorBordeGris);
            GuiSetStyle(DEFAULT, LINE_COLOR, colorBordeGris);

            GuiSetStyle(DEFAULT, BACKGROUND_COLOR, fondoSidebarGris);
            GuiPanel((Rectangle){ 0, 0, anchoSidebar, altoVentanaActual }, nullptr);

            GuiSetStyle(DEFAULT, BACKGROUND_COLOR, ColorToInt(RAYWHITE));
            GuiPanel((Rectangle){ anchoSidebar, 0, anchoPanelArbol, altoVentanaActual }, nullptr);

            GuiSetStyle(DEFAULT, BACKGROUND_COLOR, fondoOriginal);
            GuiSetStyle(DEFAULT, BORDER_COLOR_NORMAL, bordeOriginal);
            GuiSetStyle(DEFAULT, LINE_COLOR, lineaOriginal);

            bool ocupadaAnim = mostrarPopupEliminar || mostrarPopupLimite ||
                               faseAnimEliminar > 0 || animandoBusqueda || animandoRecorrido ||
                               animandoInsercion || animandoBusquedaElim ||
                               creandoNodoInsercion || esperandoBalanceoInsercion ||
                               esperandoBalanceoEliminacion;
            if (ocupadaAnim) GuiLock();

            // --- PANEL OPERACIONES ---
            GuiGroupBox((Rectangle){ panelX, yOperaciones, panelAncho, altoOperaciones }, "Operaciones");

            float yOp0 = filaY(yOperaciones, 0, margenSup, altoFila, espacioFila);
            if (insertarEditMode && insertarPlaceholder) {
                textoInsertar[0] = '\0';
                insertarPlaceholder = false;
            }
            if (GuiTextBox((Rectangle){ 20, yOp0, 200, altoFila }, textoInsertar, sizeof(textoInsertar), insertarEditMode)) {
                insertarEditMode = !insertarEditMode;
                if (insertarEditMode) {
                    eliminarEditMode = false;
                    buscarEditMode = false;
                }
            }
            if (!insertarEditMode && textoInsertar[0] == '\0') {
                TextCopy(textoInsertar, "Insertar nodo...");
                insertarPlaceholder = true;
            }
            if (GuiButton((Rectangle){ 230, yOp0, 100, altoFila }, "Insertar")) {
                if (!insertarPlaceholder && textoInsertar[0] != '\0') {
                    if (!esSoloNumeros(textoInsertar)) {
                        TextCopy(mensajePopupLimite, "Solo se permiten numeros (0 en adelante).");
                        mostrarPopupLimite = true;
                    } else {
                        int numero = atoi(textoInsertar);
                        int nodosActuales = contarNodos(raiz);

                        bool excedeNodos = (nodosActuales >= MAX_NODOS_ARBOL);
                        bool excedeNiveles = false;

                        if (!excedeNodos && raiz != nullptr && buscarNodo(raiz, numero) == nullptr) {
                            Nodo* prueba = clonarArbol(raiz);
                            prueba = insertar(prueba, numero);
                            if (altura(prueba) > MAX_NIVEL_ARBOL) {
                                excedeNiveles = true;
                            }
                            liberar(prueba);
                        }

                        if (excedeNodos) {
                            TextCopy(mensajePopupLimite, "Solo se puede insertar 31 nodos en el arbol.");
                            mostrarPopupLimite = true;
                        } else if (excedeNiveles) {
                            TextCopy(mensajePopupLimite, "Solo se puede alcanzar 4 niveles en el arbol.");
                            mostrarPopupLimite = true;
                        } else {
                            esperarEstadoArbol = false;
                            timerEstadoArbol = 0.0f;
                            nodoEncontradoAnim = nullptr;
                            mostrarTodosRojosBusqueda = false;
                            mostrarRecuadro = false;
                            animandoRecorrido = false;
                            arrastrandoScrollRecorrido = false;
                            totalPasosBusqueda = 0;
                            pasoActualBusqueda = 0;

                            valorAInsertar = numero;
                            valorObjetivoInfo = numero;

                            if (raiz == nullptr) {
                                raiz = insertarSinBalancear(raiz, numero);
                                raiz->X = centroArbolX;
                                raiz->Y = inicioArbolY;
                                raiz->posicionInicializada = true;
                                raiz->escala = 0.2f;
                                raiz->dibujarPop = true;
                                mostrarFactoresEquilibrio = true;
                                creandoNodoInsercion = false;
                                esperandoBalanceoInsercion = false;
                                esperandoBalanceoEliminacion = false;
                                animandoInsercion = false;
                                moviendoGuiaInsercion = false;
                                modoInfo = INFO_INSERTADO;
                                TextCopy(mensajeInfo, "Raiz insertada");
                                esperarEstadoArbol = true;
                                timerEstadoArbol = duracionEstadoArbol;
                            } else {
                                construirRutaComparacion(raiz, numero, pasosInsercion, totalPasosInsercion, 128);
                                pasoActualInsercion = 0;
                                timerComparacionInsercion = 0.0f;
                                timerMovimientoGuiaInsercion = 0.0f;
                                moviendoGuiaInsercion = false;
                                esperandoBalanceoInsercion = false;
                                esperandoBalanceoEliminacion = false;
                                animandoInsercion = (totalPasosInsercion > 0);
                                modoInfo = INFO_INSERTANDO;
                            }
                        }
                    }

                    textoInsertar[0] = '\0';
                    insertarPlaceholder = true;
                    TextCopy(textoInsertar, "Insertar nodo...");
                }
            }

            float yOp1 = filaY(yOperaciones, 1, margenSup, altoFila, espacioFila);
            if (eliminarEditMode && eliminarPlaceholder) {
                textoEliminar[0] = '\0';
                eliminarPlaceholder = false;
            }
            if (GuiTextBox((Rectangle){ 20, yOp1, 200, altoFila }, textoEliminar, sizeof(textoEliminar), eliminarEditMode)) {
                eliminarEditMode = !eliminarEditMode;
                if (eliminarEditMode) {
                    insertarEditMode = false;
                    buscarEditMode = false;
                }
            }
            if (!eliminarEditMode && textoEliminar[0] == '\0') {
                TextCopy(textoEliminar, "Eliminar nodo...");
                eliminarPlaceholder = true;
            }
            if (GuiButton((Rectangle){ 230, yOp1, 100, altoFila }, "Eliminar")) {
                if (!eliminarPlaceholder && textoEliminar[0] != '\0') {
                    if (esSoloNumeros(textoEliminar)) {
                        esperarEstadoArbol = false;
                        timerEstadoArbol = 0.0f;
                        nodoEncontradoAnim = nullptr;
                        mostrarTodosRojosBusqueda = false;
                        mostrarRecuadro = false;
                        animandoRecorrido = false;
                        arrastrandoScrollRecorrido = false;
                        totalPasosBusqueda = 0;
                        pasoActualBusqueda = 0;
                        esperandoBalanceoEliminacion = false;

                        int numero = atoi(textoEliminar);
                        Nodo* objetivo = buscarNodo(raiz, numero);
                        valorAEliminar = numero;
                        valorObjetivoInfo = numero;
                        nodoObjetivoAnim = objetivo;
                        eliminacionEncontrada = (objetivo != nullptr);

                        if (raiz == nullptr) {
                            animandoBusquedaElim = false;
                            moviendoGuiaElim = false;
                            modoInfo = INFO_NO_ENCONTRADO_ELIMINAR;
                            TextCopy(mensajeInfo, TextFormat("El Nodo %d no se encuentra en el arbol", numero));
                            esperarEstadoArbol = true;
                            timerEstadoArbol = duracionEstadoArbol;
                        } else {
                            construirRutaComparacion(raiz, numero, pasosEliminacion, totalPasosEliminacion, 128);
                            pasoActualEliminacion = 0;
                            timerComparacionElim = 0.0f;
                            timerMovimientoGuiaElim = 0.0f;
                            moviendoGuiaElim = false;
                            animandoBusquedaElim = (totalPasosEliminacion > 0);
                            modoInfo = INFO_ELIMINANDO;
                        }
                    }

                    textoEliminar[0] = '\0';
                    eliminarPlaceholder = true;
                    TextCopy(textoEliminar, "Eliminar nodo...");
                }
            }

            // --- PANEL BUSQUEDA ---
            GuiGroupBox((Rectangle){ panelX, yBusqueda, panelAncho, altoBusqueda }, "Busqueda");

            float yBus0 = filaY(yBusqueda, 0, margenSup, altoFila, espacioFila);
            if (buscarEditMode && buscarPlaceholder) {
                textoBuscar[0] = '\0';
                buscarPlaceholder = false;
            }
            if (GuiTextBox((Rectangle){ 20, yBus0, 200, altoFila }, textoBuscar, sizeof(textoBuscar), buscarEditMode)) {
                buscarEditMode = !buscarEditMode;
                if (buscarEditMode) {
                    insertarEditMode = false;
                    eliminarEditMode = false;
                }
            }
            if (!buscarEditMode && textoBuscar[0] == '\0') {
                TextCopy(textoBuscar, "Buscar valor...");
                buscarPlaceholder = true;
            }

            if (GuiButton((Rectangle){ 230, yBus0, 100, altoFila }, "Buscar")) {
                if (!buscarPlaceholder && textoBuscar[0] != '\0') {
                    if (esSoloNumeros(textoBuscar)) {
                        esperarEstadoArbol = false;
                        timerEstadoArbol = 0.0f;
                        int numero = atoi(textoBuscar);
                        if (raiz == nullptr) {
                            valorObjetivoInfo = numero;
                            modoInfo = INFO_NO_ENCONTRADO_BUSCAR;
                            TextCopy(mensajeInfo, TextFormat("El nodo %d no se encuentra en el arbol", numero));
                            esperarEstadoArbol = true;
                            timerEstadoArbol = duracionEstadoArbol;
                        } else {
                            valorBuscado = numero;
                            valorObjetivoInfo = valorBuscado;
                            totalPasosBusqueda = 0;
                            pasoActualBusqueda = 0;
                            busquedaEncontrada = false;
                            mostrarTodosRojosBusqueda = false;
                            mostrarRecuadro = false;
                            animandoRecorrido = false;
                            arrastrandoScrollRecorrido = false;
                            nodoVisitandoAnim = nullptr;
                            nodoEncontradoAnim = nullptr;

                            if (busqProfundidad) {
                                busquedaProfundidad(raiz, valorBuscado, rutaBusqueda, totalPasosBusqueda, 256, busquedaEncontrada);
                            } else {
                                busquedaAnchura(raiz, valorBuscado, rutaBusqueda, totalPasosBusqueda, 256, busquedaEncontrada);
                            }

                            if (totalPasosBusqueda > 0) {
                                animandoBusqueda = true;
                                moviendoGuiaBusqueda = false;
                                pasoActualBusqueda = 0;
                                nodoVisitandoAnim = rutaBusqueda[0];
                                timerComparacionBusqueda = 0.0f;
                                timerMovimientoGuiaBusqueda = 0.0f;
                                modoInfo = INFO_BUSCANDO;
                            }
                        }
                    }

                    textoBuscar[0] = '\0';
                    buscarPlaceholder = true;
                    TextCopy(textoBuscar, "Buscar valor...");
                }
            }

            float yBus1 = filaY(yBusqueda, 1, margenSup, altoFila, espacioFila);
            if (DibujarRadioButton((Rectangle){ 20, yBus1 + 4, 20, 20 }, "Profundidad", busqProfundidad)) {
                busqProfundidad = true;
            }

            float yBus2 = filaY(yBusqueda, 2, margenSup, altoFila, espacioFila);
            if (DibujarRadioButton((Rectangle){ 20, yBus2 + 4, 20, 20 }, "Anchura", !busqProfundidad)) {
                busqProfundidad = false;
            }

            // --- PANEL RECORRIDOS ---
            GuiGroupBox((Rectangle){ panelX, yRecorridos, panelAncho, altoRecorridos }, "Recorridos");

            float yRec0 = filaY(yRecorridos, 0, margenSup, altoFila, espacioFila);
            if (DibujarRadioButton((Rectangle){ 20, yRec0 + 4, 20, 20 }, "Preorden", tipoRecorrido == 0)) {
                tipoRecorrido = 0;
            }

            float yRec1 = filaY(yRecorridos, 1, margenSup, altoFila, espacioFila);
            if (DibujarRadioButton((Rectangle){ 20, yRec1 + 4, 20, 20 }, "Inorden", tipoRecorrido == 1)) {
                tipoRecorrido = 1;
            }

            float yRec2 = filaY(yRecorridos, 2, margenSup, altoFila, espacioFila);
            if (DibujarRadioButton((Rectangle){ 20, yRec2 + 4, 20, 20 }, "Postorden", tipoRecorrido == 2)) {
                tipoRecorrido = 2;
            }

            if (GuiButton((Rectangle){ 230, yRec1, 100.0f, altoFila }, "Recorrer")) {
                esperarEstadoArbol = false;
                timerEstadoArbol = 0.0f;
                nodoEncontradoAnim = nullptr;
                mostrarTodosRojosBusqueda = false;
                totalPasosBusqueda = 0;
                pasoActualBusqueda = 0;
                modoInfo = INFO_RECORRIDO;

                totalRecorrido = 0;
                tipoRecorridoMostrado = tipoRecorrido;
                scrollRecorridoX = 0.0f;
                arrastrandoScrollRecorrido = false;

                if (tipoRecorrido == 0) {
                    preorden(raiz, nodosRecorrido, totalRecorrido, 256);
                    TextCopy(mensajeInfo, "Recorrido Preorden (RID)");
                } else if (tipoRecorrido == 1) {
                    inorden(raiz, nodosRecorrido, totalRecorrido, 256);
                    TextCopy(mensajeInfo, "Recorrido Inorden (IRD)");
                } else if (tipoRecorrido == 2) {
                    postorden(raiz, nodosRecorrido, totalRecorrido, 256);
                    TextCopy(mensajeInfo, "Recorrido Postorden (IDR)");
                }
                indiceAnimRecorrido = 0;
                timerRecorrido = 0.0f;
                mostrarRecuadro = true;
                animandoRecorrido = (totalRecorrido > 0);
                if (!animandoRecorrido) {
                    esperarEstadoArbol = true;
                    timerEstadoArbol = duracionEstadoArbol;
                }
            }

            // --- TERCER PANEL: INFORMACION ---
            Rectangle recInformacion = { panelX, yInformacion, panelAncho, altoInformacion };
            dibujarPanelConTitulo(
                recInformacion,
                "Informacion",
                Fade(LIGHTGRAY, 0.2f),
                LIGHTGRAY,
                DARKGRAY
            );

            Nodo* nodoInfoActual = nullptr;
            int dirInfoActual = 0;
            float tiempoInfoEnPaso = duracionComparacionPaso;

            if (modoInfo == INFO_INSERTANDO && pasoActualInsercion < totalPasosInsercion) {
                nodoInfoActual = pasosInsercion[pasoActualInsercion].nodo;
                dirInfoActual = pasosInsercion[pasoActualInsercion].direccion;
                tiempoInfoEnPaso = timerComparacionInsercion;
            } else if (modoInfo == INFO_ELIMINANDO && pasoActualEliminacion < totalPasosEliminacion) {
                nodoInfoActual = pasosEliminacion[pasoActualEliminacion].nodo;
                dirInfoActual = pasosEliminacion[pasoActualEliminacion].direccion;
                tiempoInfoEnPaso = timerComparacionElim;
            } else if (modoInfo == INFO_BUSCANDO) {
                nodoInfoActual = nodoVisitandoAnim;
                tiempoInfoEnPaso = timerComparacionBusqueda;
            }

            int totalNodosArbol = contarNodos(raiz);
            int nivelMaximoArbol = (raiz != nullptr) ? altura(raiz) : -1;

            dibujarContenidoPanelInformacion(
                recInformacion,
                modoInfo,
                mensajeInfo,
                valorObjetivoInfo,
                nodoInfoActual,
                dirInfoActual,
                tiempoInfoEnPaso,
                tiempoAparicionDerecho,
                tiempoAparicionComparacion,
                tiempoAparicionDireccion,
                tiempoAparicionResultadoBusqueda,
                totalNodosArbol,
                nivelMaximoArbol
            );

            GuiUnlock();

            // --- DIBUJO DEL ARBOL EN EL SEGUNDO PANEL ---
            Nodo* nodoAmarillo = nullptr;
            if (animandoBusqueda) nodoAmarillo = nodoVisitandoAnim;
            else if (animandoRecorrido) nodoAmarillo = nodoResaltadoRecorrido;
            else if (animandoInsercion || creandoNodoInsercion) nodoAmarillo = nullptr;
            else if (animandoBusquedaElim && pasoActualEliminacion < totalPasosEliminacion) nodoAmarillo = pasosEliminacion[pasoActualEliminacion].nodo;
            else nodoAmarillo = nodoReemplazoAnim;

            Nodo* nodoRojoActivo = nullptr;
            if (eliminacionEncontrada && nodoObjetivoAnim != nullptr) {
                if (animandoBusquedaElim) {
                    if (pasoActualEliminacion == totalPasosEliminacion - 1 &&
                        !moviendoGuiaElim &&
                        timerComparacionElim >= tiempoAparicionDireccion) {
                        nodoRojoActivo = nodoObjetivoAnim;
                    }
                } else if (mostrarPopupEliminar || faseAnimEliminar > 0) {
                    nodoRojoActivo = nodoObjetivoAnim;
                }
            }

            Nodo** listaRojos = nullptr;
            int cantRojos = 0;

            if (animandoBusqueda) {
                listaRojos = rutaBusqueda;
                cantRojos = pasoActualBusqueda;
            } else if (mostrarTodosRojosBusqueda) {
                listaRojos = rutaBusqueda;
                cantRojos = totalPasosBusqueda;
            }

            dibujarArbolGrafico(
                raiz,
                nodoAmarillo,
                nodoRojoActivo,
                nodoEncontradoAnim,
                listaRojos,
                cantRojos,
                &guiaActual,
                &creacionActual,
                mostrarFactoresEquilibrio
            );

            // --- RECUADRO INFERIOR DE RECORRIDOS CON SCROLL ---
            dibujarRecuadroRecorrido(
                nodosRecorrido,
                totalRecorrido,
                tipoRecorridoMostrado,
                indiceAnimRecorrido,
                animandoRecorrido,
                mostrarRecuadro,
                anchoSidebar,
                anchoPanelArbol,
                scrollRecorridoX,
                arrastrandoScrollRecorrido,
                offsetArrastreScroll
            );

            // --- VENTANA EMERGENTE PARA LIMITACIONES (0 EN ADELANTE / 31 NODOS / 4 NIVELES) ---
            if (mostrarPopupLimite) {
                DrawRectangle((int)anchoSidebar, 0, (int)anchoPanelArbol, GetScreenHeight(), Fade(BLACK, 0.25f));

                float winW = 390.0f;
                float winH = 155.0f;
                float winX = centroArbolX - winW * 0.5f;
                float winY = (GetScreenHeight() * 0.5f) - winH * 0.5f;

                if (GuiWindowBox((Rectangle){ winX, winY, winW, winH }, "Limite del arbol")) {
                    mostrarPopupLimite = false;
                }

                GuiLabel((Rectangle){ winX + 18, winY + 38, winW - 36, 44 }, mensajePopupLimite);

                if (GuiButton((Rectangle){ winX + (winW - 110.0f) * 0.5f, winY + 96, 110.0f, 34.0f }, "Aceptar")) {
                    mostrarPopupLimite = false;
                }
            }

            // --- VENTANA EMERGENTE PARA NODO CON 2 HIJOS ---
            if (mostrarPopupEliminar && nodoObjetivoAnim != nullptr) {
                DrawRectangle((int)anchoSidebar, 0, (int)anchoPanelArbol, GetScreenHeight(), Fade(BLACK, 0.25f));

                float winW = 380.0f;
                float winH = 185.0f;
                float winX = centroArbolX - winW * 0.5f;
                float winY = (GetScreenHeight() * 0.5f) - winH * 0.5f;

                Nodo* pred = obtenerPredecesor(nodoObjetivoAnim);
                Nodo* suc = obtenerSucesor(nodoObjetivoAnim);

                char tituloPopup[96];
                TextCopy(tituloPopup, TextFormat("Eliminar nodo %d (2 hijos)", valorAEliminar));
                if (GuiWindowBox((Rectangle){ winX, winY, winW, winH }, tituloPopup)) {
                    mostrarPopupEliminar = false;
                    nodoObjetivoAnim = nullptr;
                    modoInfo = INFO_GENERAL;
                    TextCopy(mensajeInfo, "Eliminacion cancelada");
                    esperarEstadoArbol = true;
                    timerEstadoArbol = duracionEstadoArbol;
                }

                GuiLabel((Rectangle){ winX + 18, winY + 34, winW - 36, 24 }, "Elige el metodo de reemplazo:");

                char textoPred[96];
                TextCopy(textoPred, TextFormat("Mayor de los menores (Predecesor: %d)", pred ? pred->valor : 0));
                if (GuiButton((Rectangle){ winX + 18, winY + 66, winW - 36, 36 }, textoPred)) {
                    usarPredecesor = true;
                    mostrarPopupEliminar = false;
                    faseAnimEliminar = 1;
                    timerAnimEliminar = 0.70f;
                    modoInfo = INFO_GENERAL;
                    TextCopy(mensajeInfo, "Animando eliminacion por Predecesor...");
                }

                char textoSuc[96];
                TextCopy(textoSuc, TextFormat("Menor de los mayores (Sucesor: %d)", suc ? suc->valor : 0));
                if (GuiButton((Rectangle){ winX + 18, winY + 112, winW - 36, 36 }, textoSuc)) {
                    usarPredecesor = false;
                    mostrarPopupEliminar = false;
                    faseAnimEliminar = 1;
                    timerAnimEliminar = 0.70f;
                    modoInfo = INFO_GENERAL;
                    TextCopy(mensajeInfo, "Animando eliminacion por Sucesor...");
                }
            }

        EndDrawing();
    }

    liberar(raiz);
    CloseWindow();
}

#endif // INTERFAZ_H
