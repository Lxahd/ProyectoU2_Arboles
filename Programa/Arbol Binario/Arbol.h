#ifndef ARBOL_H
#define ARBOL_H

#include <raylib.h>
#include <string>
#include <cmath>

struct Nodo {
    int valor;
    Nodo* izquierdo;
    Nodo* derecho;

    // Para raylib
    float X, Y, escala;
    bool posicionInicializada;
    bool dibujarPop;
};

struct GuiaComparacion {
    bool activa;
    Nodo* nodoActual;
    Nodo* nodoDestino; // Si no es nullptr, arrastra directamente hacia este nodo
    int direccion;     // -1 = izquierda, 1 = derecha, 0 = sin desplazamiento
    float progreso;    // 0.0f a 1.0f
    float sepX;
    float sepY;
};

struct AnimacionCreacionNodo {
    bool activa;
    int valor;
    float origenX;
    float origenY;
    float destinoX;
    float destinoY;
    float progresoLinea; // 0.0f a 1.0f
    float progresoNodo;  // 0.0f a 1.0f
};

int altura(Nodo* raiz) {
    if (raiz == nullptr) return -1;
    int izq = altura(raiz->izquierdo);
    int der = altura(raiz->derecho);

    return (izq > der ? izq : der) + 1;
}

int contarNodos(Nodo* raiz) {
    if (raiz == nullptr) return 0;
    return 1 + contarNodos(raiz->izquierdo) + contarNodos(raiz->derecho);
}

int factorEquilibrio(Nodo* raiz) {
    if (raiz == nullptr) return 0;
    return altura(raiz->izquierdo) - altura(raiz->derecho);
}

bool tieneDesequilibrio(Nodo* raiz) {
    if (raiz == nullptr) return false;
    int fe = factorEquilibrio(raiz);
    if (fe >= 2 || fe <= -2) return true;
    return tieneDesequilibrio(raiz->izquierdo) || tieneDesequilibrio(raiz->derecho);
}

Nodo* rotarDerecha(Nodo* y) {
    if (y == nullptr || y->izquierdo == nullptr) return y;
    Nodo* x = y->izquierdo;
    Nodo* temp = x->derecho;

    x->derecho = y;
    y->izquierdo = temp;
    return x;
}

Nodo* rotarIzquierda(Nodo* x) {
    if (x == nullptr || x->derecho == nullptr) return x;
    Nodo* y = x->derecho;
    Nodo* temp = y->izquierdo;

    y->izquierdo = x;
    x->derecho = temp;
    return y;
}

Nodo* balancearArbol(Nodo* raiz, int clave) {
    if (raiz == nullptr) return nullptr;
    int factor = factorEquilibrio(raiz);

    // Caso II
    if (factor > 1 && raiz->izquierdo != nullptr && clave < raiz->izquierdo->valor) {
        return rotarDerecha(raiz);
    }

    // CASO DD
    if (factor < -1 && raiz->derecho != nullptr && clave > raiz->derecho->valor) {
        return rotarIzquierda(raiz);
    }

    // Caso ID
    if (factor > 1 && raiz->izquierdo != nullptr && clave > raiz->izquierdo->valor) {
        raiz->izquierdo = rotarIzquierda(raiz->izquierdo);
        return rotarDerecha(raiz);
    }

    // Caso DI
    if (factor < -1 && raiz->derecho != nullptr && clave < raiz->derecho->valor) {
        raiz->derecho = rotarDerecha(raiz->derecho);
        return rotarIzquierda(raiz);
    }
    return raiz;
}

Nodo* balancearTrasInsercion(Nodo* raiz, int clave) {
    if (raiz == nullptr) return nullptr;

    if (clave < raiz->valor) {
        raiz->izquierdo = balancearTrasInsercion(raiz->izquierdo, clave);
    } else if (clave > raiz->valor) {
        raiz->derecho = balancearTrasInsercion(raiz->derecho, clave);
    }

    return balancearArbol(raiz, clave);
}

Nodo* balancearTrasEliminacion(Nodo* raiz) {
    if (raiz == nullptr) return nullptr;

    raiz->izquierdo = balancearTrasEliminacion(raiz->izquierdo);
    raiz->derecho = balancearTrasEliminacion(raiz->derecho);

    int factor = factorEquilibrio(raiz);

    if (factor > 1) {
        if (factorEquilibrio(raiz->izquierdo) < 0) {
            raiz->izquierdo = rotarIzquierda(raiz->izquierdo);
        }
        return rotarDerecha(raiz);
    }

    if (factor < -1) {
        if (factorEquilibrio(raiz->derecho) > 0) {
            raiz->derecho = rotarDerecha(raiz->derecho);
        }
        return rotarIzquierda(raiz);
    }

    return raiz;
}

Nodo* crearNodo(int clave) {
    Nodo* nuevo = new Nodo();
    nuevo->valor = clave;
    nuevo->izquierdo = nullptr;
    nuevo->derecho = nullptr;
    nuevo->X = 0;
    nuevo->Y = 0;
    nuevo->escala = 1.0f;
    nuevo->posicionInicializada = false;
    nuevo->dibujarPop = false;

    return nuevo;
}

Nodo* clonarArbol(Nodo* raiz) {
    if (raiz == nullptr) return nullptr;
    Nodo* copia = crearNodo(raiz->valor);
    copia->izquierdo = clonarArbol(raiz->izquierdo);
    copia->derecho = clonarArbol(raiz->derecho);
    return copia;
}

Nodo* insertarSinBalancear(Nodo* raiz, int clave) {
    if (raiz == nullptr) {
        return crearNodo(clave);
    }

    if (clave < raiz->valor) {
        raiz->izquierdo = insertarSinBalancear(raiz->izquierdo, clave);
    } else if (clave > raiz->valor) {
        raiz->derecho = insertarSinBalancear(raiz->derecho, clave);
    }

    return raiz;
}

Nodo* insertar(Nodo* raiz, int clave) {
    if (raiz == nullptr) {
        return crearNodo(clave);
    }

    if (clave < raiz->valor) {
        raiz->izquierdo = insertar(raiz->izquierdo, clave);
    } else if (clave > raiz->valor) {
        raiz->derecho = insertar(raiz->derecho, clave);
    } else {
        return raiz;
    }

    return balancearArbol(raiz, clave);
}

Nodo* buscarNodo(Nodo* raiz, int clave) {
    if (raiz == nullptr || raiz->valor == clave) return raiz;
    if (clave < raiz->valor) return buscarNodo(raiz->izquierdo, clave);
    return buscarNodo(raiz->derecho, clave);
}

void busquedaProfundidad(Nodo* raiz, int clave, Nodo* ruta[], int &cantidad, int maxCapacidad, bool &encontrado) {
    if (raiz == nullptr || encontrado || cantidad >= maxCapacidad) return;

    ruta[cantidad++] = raiz;
    if (raiz->valor == clave) {
        encontrado = true;
        return;
    }

    busquedaProfundidad(raiz->izquierdo, clave, ruta, cantidad, maxCapacidad, encontrado);
    busquedaProfundidad(raiz->derecho, clave, ruta, cantidad, maxCapacidad, encontrado);
}

void busquedaAnchura(Nodo* raiz, int clave, Nodo* ruta[], int& cantidad, int maxCap, bool& encontrado) {
    if (raiz == nullptr) return;

    Nodo* cola[256];
    int frente = 0;
    int finalCola = 0;
    cola[finalCola++] = raiz;

    while (frente < finalCola && cantidad < maxCap) {
        Nodo* actual = cola[frente++];
        ruta[cantidad++] = actual;

        if (actual->valor == clave) {
            encontrado = true;
            return;
        }

        if (actual->izquierdo != nullptr && finalCola < 256) {
            cola[finalCola++] = actual->izquierdo;
        }
        if (actual->derecho != nullptr && finalCola < 256) {
            cola[finalCola++] = actual->derecho;
        }
    }
}

Nodo* obtenerPredecesor(Nodo* nodo) {
    if (nodo == nullptr || nodo->izquierdo == nullptr) return nullptr;
    Nodo* actual = nodo->izquierdo;
    while (actual->derecho != nullptr) actual = actual->derecho;
    return actual;
}

Nodo* obtenerSucesor(Nodo* nodo) {
    if (nodo == nullptr || nodo->derecho == nullptr) return nullptr;
    Nodo* actual = nodo->derecho;
    while (actual->izquierdo != nullptr) actual = actual->izquierdo;
    return actual;
}

Nodo* eliminarSinBalancear(Nodo* raiz, int clave, bool menorMayor) {
    if (raiz == nullptr) return raiz;

    if (clave < raiz->valor) {
        raiz->izquierdo = eliminarSinBalancear(raiz->izquierdo, clave, menorMayor);
    } else if (clave > raiz->valor) {
        raiz->derecho = eliminarSinBalancear(raiz->derecho, clave, menorMayor);
    } else {
        // Caso 1: Nodo hoja
        if (raiz->izquierdo == nullptr && raiz->derecho == nullptr) {
            delete raiz;
            return nullptr;
        }

        // Caso 2: Nodo con un hijo
        if (raiz->izquierdo == nullptr) {
            Nodo* aux = raiz->derecho;
            delete raiz;
            return aux;
        }
        if (raiz->derecho == nullptr) {
            Nodo* aux = raiz->izquierdo;
            delete raiz;
            return aux;
        }

        // Caso 3: Nodo con dos hijos
        if (menorMayor) {
            Nodo* predecesor = raiz->izquierdo;
            while (predecesor->derecho != nullptr) predecesor = predecesor->derecho;
            raiz->valor = predecesor->valor;
            raiz->escala = 0.2f;
            raiz->dibujarPop = true; // Efecto pop al reemplazar el valor
            raiz->izquierdo = eliminarSinBalancear(raiz->izquierdo, predecesor->valor, menorMayor);
        } else {
            Nodo* sucesor = raiz->derecho;
            while (sucesor->izquierdo != nullptr) sucesor = sucesor->izquierdo;
            raiz->valor = sucesor->valor;
            raiz->escala = 0.2f;
            raiz->dibujarPop = true; // Efecto pop al reemplazar el valor
            raiz->derecho = eliminarSinBalancear(raiz->derecho, sucesor->valor, menorMayor);
        }
    }

    return raiz;
}

Nodo* eliminar(Nodo* raiz, int clave, bool menorMayor) {
    raiz = eliminarSinBalancear(raiz, clave, menorMayor);
    if (raiz == nullptr) return nullptr;
    return balancearTrasEliminacion(raiz);
}

void preorden(Nodo* raiz, Nodo* arreglo[], int& cantidad, int maxCapacidad) {
    if (raiz == nullptr || cantidad >= maxCapacidad) return;
    arreglo[cantidad++] = raiz;
    preorden(raiz->izquierdo, arreglo, cantidad, maxCapacidad);
    preorden(raiz->derecho, arreglo, cantidad, maxCapacidad);
}

void inorden(Nodo* raiz, Nodo* arreglo[], int& cantidad, int maxCapacidad) {
    if (raiz == nullptr || cantidad >= maxCapacidad) return;
    inorden(raiz->izquierdo, arreglo, cantidad, maxCapacidad);
    if (cantidad < maxCapacidad) {
        arreglo[cantidad++] = raiz;
    }
    inorden(raiz->derecho, arreglo, cantidad, maxCapacidad);
}

void postorden(Nodo* raiz, Nodo* arreglo[], int& cantidad, int maxCapacidad) {
    if (raiz == nullptr || cantidad >= maxCapacidad) return;
    postorden(raiz->izquierdo, arreglo, cantidad, maxCapacidad);
    postorden(raiz->derecho, arreglo, cantidad, maxCapacidad);
    if (cantidad < maxCapacidad) {
        arreglo[cantidad++] = raiz;
    }
}

void liberar(Nodo* raiz) {
    if (raiz == nullptr) return;
    liberar(raiz->izquierdo);
    liberar(raiz->derecho);
    delete raiz;
}

void animacionArbol(Nodo* raiz, float x, float y, float sepX, float sepY) {
    if (raiz == nullptr) return;

    if (!raiz->posicionInicializada) {
        raiz->X = x;
        raiz->Y = y;
        raiz->posicionInicializada = true;
    } else {
        float dt = GetFrameTime();
        if (dt > 0.0f) {
            float alpha = 1.0f - (float)pow(0.001, dt * 3.5);
            if (alpha > 1.0f) alpha = 1.0f;
            raiz->X += (x - raiz->X) * alpha;
            raiz->Y += (y - raiz->Y) * alpha;
        }
        if (fabs(x - raiz->X) < 0.25f) raiz->X = x;
        if (fabs(y - raiz->Y) < 0.25f) raiz->Y = y;
    }

    if (raiz->dibujarPop) {
        raiz->escala += GetFrameTime() * 2.0f;
        if (raiz->escala >= 1.15f) {
            raiz->escala = 1.0f;
            raiz->dibujarPop = false;
        }
    }

    float siguienteSep = sepX * 0.5f;

    if (raiz->izquierdo != nullptr)
        animacionArbol(raiz->izquierdo, x - sepX, y + sepY, siguienteSep, sepY);
    if (raiz->derecho != nullptr)
        animacionArbol(raiz->derecho, x + sepX, y + sepY, siguienteSep, sepY);
}

float obtenerSepXEnNodo(Nodo* raiz, Nodo* objetivo, float sepActual) {
    if (raiz == nullptr || objetivo == nullptr) return sepActual;
    if (raiz == objetivo) return sepActual;

    float siguienteSep = sepActual * 0.5f;
    if (objetivo->valor < raiz->valor && raiz->izquierdo != nullptr) {
        return obtenerSepXEnNodo(raiz->izquierdo, objetivo, siguienteSep);
    }
    if (objetivo->valor > raiz->valor && raiz->derecho != nullptr) {
        return obtenerSepXEnNodo(raiz->derecho, objetivo, siguienteSep);
    }
    return sepActual;
}

Color obtenerColorFactorEquilibrio(int fe) {
    if (fe >= 2 || fe <= -2) return RED;
    if (fe == 1) return (Color){ 85, 210, 85, 255 }; // Verde claro
    if (fe == -1) return DARKGREEN;                 // Verde oscuro
    return BLUE;                                    // 0: azul
}

// lado: 0 = raiz (arriba centro), -1 = hijo izquierdo, 1 = hijo derecho
void dibujarFactorEquilibrioEnPosicion(float cx, float cy, float escala, int fe, int lado) {
    float tamBase = 50.0f;
    float tam = tamBase * escala;
    float top = cy - tam * 0.5f;

    int tamFuenteFe = (int)(15.0f * escala);
    if (tamFuenteFe < 6) tamFuenteFe = 6;

    const char* txtFe = (fe > 0) ? TextFormat("+%d", fe) : TextFormat("%d", fe);
    int anchoFe = MeasureText(txtFe, tamFuenteFe);
    float margen = 2.0f * escala;
    float acercamientoCentro = tam * 0.22f;

    int posX = 0;
    int posY = (int)(top - (float)tamFuenteFe - margen);

    if (lado == 0) {
        // Si es raiz: parte superior central del cuadro
        posX = (int)(cx - (float)anchoFe * 0.5f);
    } else if (lado == -1) {
        // Hijo izquierdo: acercado al centro superior externo sin llegar al centro
        posX = (int)(cx - acercamientoCentro - (float)anchoFe - margen);
    } else {
        // Hijo derecho: acercado al centro superior externo sin llegar al centro
        posX = (int)(cx + acercamientoCentro + margen);
    }

    DrawText(txtFe, posX, posY, tamFuenteFe, obtenerColorFactorEquilibrio(fe));
}

void dibujarCuadroEnPosicion(float cx, float cy, float escala, int valor, int tipoResaltado) {
    float tamBase = 50.0f;
    float tam = tamBase * escala;
    float posX = cx - tam * 0.5f;
    float posY = cy - tam * 0.5f;

    int tamFuente = (int)(24.0f * escala);
    if (tamFuente < 4) tamFuente = 4;

    const char* textoMostrar = TextFormat("%d", valor);
    int anchoTexto = MeasureText(textoMostrar, tamFuente);
    int textoX = (int)(posX + (tam - anchoTexto) * 0.5f);
    int textoY = (int)(posY + (tam - tamFuente) * 0.5f);

    Color relleno = SKYBLUE;
    Color borde = DARKBLUE;

    if (tipoResaltado == 1) {
        relleno = GOLD;
        borde = ORANGE;
    } else if (tipoResaltado == 2) {
        relleno = (Color){ 255, 110, 110, 255 };
        borde = RED;
    } else if (tipoResaltado == 3) {
        relleno = (Color){ 110, 230, 130, 255 };
        borde = DARKGREEN;
    }

    DrawRectangle((int)posX, (int)posY, (int)tam, (int)tam, relleno);
    DrawRectangleLines((int)posX, (int)posY, (int)tam, (int)tam, borde);
    DrawText(textoMostrar, textoX, textoY, tamFuente, BLACK);
}

// tipoResaltado: 0 = normal, 1 = amarillo (actual/reemplazo), 2 = rojo (no coincide/eliminar), 3 = verde (encontrado)
void dibujarNodo(Nodo* nodo, int tipoResaltado, bool mostrarFE, int lado) {
    if (nodo == nullptr) return;
    dibujarCuadroEnPosicion(nodo->X, nodo->Y, nodo->escala, nodo->valor, tipoResaltado);
    if (mostrarFE) {
        dibujarFactorEquilibrioEnPosicion(nodo->X, nodo->Y, nodo->escala, factorEquilibrio(nodo), lado);
    }
}

bool esNodoDescartado(Nodo* nodo, Nodo* ruta[], int cantidad) {
    if (ruta == nullptr || cantidad <= 0) return false;
    for (int i = 0; i < cantidad; i++) {
        if (ruta[i] == nodo) return true;
    }
    return false;
}

void dibujarGuiaComparacion(const GuiaComparacion& guia) {
    if (!guia.activa || guia.nodoActual == nullptr) return;

    float tamNodo = 50.0f * guia.nodoActual->escala;
    float tamCaja = tamNodo;

    float startX = guia.nodoActual->X - tamCaja * 0.5f;
    float startY = guia.nodoActual->Y - tamCaja * 0.5f;

    float targetX = startX;
    float targetY = startY;

    if (guia.nodoDestino != nullptr) {
        float tamDest = 50.0f * guia.nodoDestino->escala;
        targetX = guia.nodoDestino->X - tamDest * 0.5f;
        targetY = guia.nodoDestino->Y - tamDest * 0.5f;
    } else {
        float pasoHoriz = (guia.sepX > 12.0f) ? guia.sepX : 36.0f;
        float pasoVert = (guia.sepY > 12.0f) ? guia.sepY : 68.0f;

        if (guia.direccion == -1) {
            if (guia.nodoActual->izquierdo != nullptr) {
                targetX = guia.nodoActual->izquierdo->X - tamCaja * 0.5f;
                targetY = guia.nodoActual->izquierdo->Y - tamCaja * 0.5f;
            } else {
                targetX = (guia.nodoActual->X - pasoHoriz) - tamCaja * 0.5f;
                targetY = (guia.nodoActual->Y + pasoVert) - tamCaja * 0.5f;
            }
        } else if (guia.direccion == 1) {
            if (guia.nodoActual->derecho != nullptr) {
                targetX = guia.nodoActual->derecho->X - tamCaja * 0.5f;
                targetY = guia.nodoActual->derecho->Y - tamCaja * 0.5f;
            } else {
                targetX = (guia.nodoActual->X + pasoHoriz) - tamCaja * 0.5f;
                targetY = (guia.nodoActual->Y + pasoVert) - tamCaja * 0.5f;
            }
        }
    }

    float t = guia.progreso;
    if (t < 0.0f) t = 0.0f;
    if (t > 1.0f) t = 1.0f;
    float smoothT = t * t * (3.0f - 2.0f * t);

    float curX = startX + (targetX - startX) * smoothT;
    float curY = startY + (targetY - startY) * smoothT;

    Rectangle recGuia = { curX, curY, tamCaja, tamCaja };
    DrawRectangleLinesEx(recGuia, 3.0f, DARKBLUE);
}

void dibujarLineaCreacionNodo(const AnimacionCreacionNodo& anim) {
    if (!anim.activa) return;

    float tl = anim.progresoLinea;
    if (tl < 0.0f) tl = 0.0f;
    if (tl > 1.0f) tl = 1.0f;
    float smoothL = tl * tl * (3.0f - 2.0f * tl);

    float finX = anim.origenX + (anim.destinoX - anim.origenX) * smoothL;
    float finY = anim.origenY + (anim.destinoY - anim.origenY) * smoothL;

    DrawLineEx((Vector2){ anim.origenX, anim.origenY }, (Vector2){ finX, finY }, 2.0f, DARKGRAY);
}

void dibujarCuadroCreacionNodo(const AnimacionCreacionNodo& anim, bool mostrarFE) {
    if (!anim.activa) return;

    float tl = anim.progresoLinea;
    if (tl < 1.0f) tl = 0.0f;
    else tl = 1.0f;

    if (tl >= 1.0f && anim.progresoNodo > 0.0f) {
        float tn = anim.progresoNodo;
        if (tn < 0.0f) tn = 0.0f;
        if (tn > 1.0f) tn = 1.0f;
        float smoothN = tn * tn * (3.0f - 2.0f * tn);
        float escalaActual = 0.15f + 0.85f * smoothN;
        dibujarCuadroEnPosicion(anim.destinoX, anim.destinoY, escalaActual, anim.valor, 0);
        if (mostrarFE) {
            int ladoCreacion = (anim.destinoX < anim.origenX) ? -1 : 1;
            dibujarFactorEquilibrioEnPosicion(anim.destinoX, anim.destinoY, escalaActual, 0, ladoCreacion);
        }
    }
}

void dibujarRamasArbol(Nodo* raiz) {
    if (raiz == nullptr) return;
    if (raiz->izquierdo != nullptr) {
        DrawLine((int)raiz->X, (int)raiz->Y, (int)raiz->izquierdo->X, (int)raiz->izquierdo->Y, DARKGRAY);
        dibujarRamasArbol(raiz->izquierdo);
    }
    if (raiz->derecho != nullptr) {
        DrawLine((int)raiz->X, (int)raiz->Y, (int)raiz->derecho->X, (int)raiz->derecho->Y, DARKGRAY);
        dibujarRamasArbol(raiz->derecho);
    }
}

void dibujarNodosArbol(
    Nodo* raiz,
    Nodo* nodoAmarillo,
    Nodo* nodoRojo,
    Nodo* nodoVerde,
    Nodo* rutaDescartados[],
    int cantDescartados,
    bool mostrarFE,
    int lado
) {
    if (raiz == nullptr) return;

    if (raiz->izquierdo != nullptr) {
        dibujarNodosArbol(raiz->izquierdo, nodoAmarillo, nodoRojo, nodoVerde, rutaDescartados, cantDescartados, mostrarFE, -1);
    }
    if (raiz->derecho != nullptr) {
        dibujarNodosArbol(raiz->derecho, nodoAmarillo, nodoRojo, nodoVerde, rutaDescartados, cantDescartados, mostrarFE, 1);
    }

    int estado = 0;
    if (raiz == nodoVerde) {
        estado = 3;
    } else if (raiz == nodoAmarillo) {
        estado = 1;
    } else if (raiz == nodoRojo || esNodoDescartado(raiz, rutaDescartados, cantDescartados)) {
        estado = 2;
    }

    dibujarNodo(raiz, estado, mostrarFE, lado);
}

void dibujarArbolGrafico(
    Nodo* raiz,
    Nodo* nodoAmarillo = nullptr,
    Nodo* nodoRojo = nullptr,
    Nodo* nodoVerde = nullptr,
    Nodo* rutaDescartados[] = nullptr,
    int cantDescartados = 0,
    const GuiaComparacion* guia = nullptr,
    const AnimacionCreacionNodo* creacion = nullptr,
    bool mostrarFactorEquilibrio = false
) {
    // 1. Todas las líneas y ramas van detrás de cualquier nodo
    dibujarRamasArbol(raiz);
    if (creacion != nullptr && creacion->activa) {
        dibujarLineaCreacionNodo(*creacion);
    }

    // 2. Nodos existentes, nodo recién creado y cuadro guía encima
    dibujarNodosArbol(raiz, nodoAmarillo, nodoRojo, nodoVerde, rutaDescartados, cantDescartados, mostrarFactorEquilibrio, 0);
    if (creacion != nullptr && creacion->activa) {
        dibujarCuadroCreacionNodo(*creacion, mostrarFactorEquilibrio);
    }
    if (guia != nullptr && guia->activa) {
        dibujarGuiaComparacion(*guia);
    }
}

#endif // ARBOL_H
