#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include <stdlib.h>
#include <math.h>

#define PI 3.14159265f

#define TAMANHO_TELA 700

// Índices para o estado de cada tecla
enum { CIMA, BAIXO, ESQUERDA, DIREITA, ESPACO };
int teclas[5] = {0, 0, 0, 0, 0}; // 0 = solta, 1 = pressionada

struct Ponto {
    float x;
    float y;
};

struct Nave {
    struct Ponto cord;
    float angulo;
};

struct Nave nave = {{0.0f, 0.0f}, 0.0f};

struct Tiro {
    struct Ponto cord;
    float angulo;
};

typedef struct elementoTiro {
    struct Tiro dados;
    struct elementoTiro *prox;
} ElemTiro;

typedef struct filaTiro {
    ElemTiro *inicio;
    ElemTiro *final;
    int qtd;
} FilaTiro;

FilaTiro* filaTiros = NULL;

FilaTiro* cria_FilaTiro(void) {
    FilaTiro* fi = (FilaTiro*) malloc(sizeof(FilaTiro));
    if (fi != NULL) {
        fi->final = NULL;
        fi->inicio = NULL;
        fi->qtd = 0;
    }
    return fi;
}

void libera_FilaTiro(FilaTiro* fi) {
    if (fi != NULL) {
        ElemTiro* no;
        while (fi->inicio != NULL) {
            no = fi->inicio;
            fi->inicio = fi->inicio->prox;
            free(no);
        }
        free(fi);
    }
}

int consulta_FilaTiro(FilaTiro* fi, struct Tiro *t) {
    if (fi == NULL)
        return 0;
    if (fi->inicio == NULL) // fila vazia
        return 0;
    *t = fi->inicio->dados;
    return 1;
}

int insere_FilaTiro(FilaTiro* fi, struct Tiro t) {
    if (fi == NULL)
        return 0;
    ElemTiro *no = (ElemTiro*) malloc(sizeof(ElemTiro));
    if (no == NULL)
        return 0;
    no->dados = t;
    no->prox = NULL;
    if (fi->final == NULL) // fila vazia
        fi->inicio = no;
    else
        fi->final->prox = no;
    fi->final = no;
    fi->qtd++;
    return 1;
}

int remove_FilaTiro(FilaTiro* fi) {
    if (fi == NULL)
        return 0;
    if (fi->inicio == NULL) // fila vazia
        return 0;
    ElemTiro *no = fi->inicio;
    fi->inicio = fi->inicio->prox;
    if (fi->inicio == NULL) // fila ficou vazia
        fi->final = NULL;
    free(no);
    fi->qtd--;
    return 1;
}

int tamanho_FilaTiro(FilaTiro* fi) {
    if (fi == NULL)
        return 0;
    return fi->qtd;
}

void desenharNave(struct Nave n) {
    glPushMatrix();
        glTranslatef(n.cord.x, n.cord.y, 0.0f);
        glRotatef(n.angulo, 0.0f, 0.0f, 1.0f);

        glBegin(GL_TRIANGLES);
            glColor3f(1.0f, 0.0f, 0.0f);
            glVertex2f(-0.03f, -0.03f);

            glColor3f(1.0f, 0.0f, 0.0f);
            glVertex2f(0.03f, -0.03f);

            glColor3f(1.0f, 0.0f, 0.0f);
            glVertex2f(0.0f, 0.03f);
        glEnd();
    glPopMatrix();
}

void desenharTiro(struct Tiro t) {
    glPushMatrix();
        glTranslatef(t.cord.x, t.cord.y, 0.0f);
        glRotatef(t.angulo, 0.0f, 0.0f, 1.0f);

        glColor3f(1.0f, 1.0f, 0.0f); // Amarelo
        glBegin(GL_QUADS);
            glVertex2f(-0.005f, -0.015f); // Inferior esquerdo
            glVertex2f( 0.005f, -0.015f); // Inferior direito
            glVertex2f( 0.005f,  0.015f); // Superior direito
            glVertex2f(-0.005f,  0.015f); // Superior esquerdo
        glEnd();
    glPopMatrix();
}

void desenha(void) {
    int i;
    glClear(GL_COLOR_BUFFER_BIT);
    desenharNave(nave);

    int qtdTiros = tamanho_FilaTiro(filaTiros);
    for (i = 0; i < qtdTiros; i++) {
        struct Tiro tiro;
        consulta_FilaTiro(filaTiros, &tiro);
        remove_FilaTiro(filaTiros);
        desenharTiro(tiro);
        insere_FilaTiro(filaTiros, tiro);
    }
    glutSwapBuffers();
}

void teclaPressionada(int tecla, int x, int y) {
    (void)x; (void)y;
    switch (tecla) {
        case GLUT_KEY_UP:    teclas[CIMA]     = 1; break;
        case GLUT_KEY_DOWN:  teclas[BAIXO]    = 1; break;
        case GLUT_KEY_LEFT:  teclas[ESQUERDA] = 1; break;
        case GLUT_KEY_RIGHT: teclas[DIREITA]  = 1; break;
    }
}

void teclaSolta(int tecla, int x, int y) {
    (void)x; (void)y;
    switch (tecla) {
        case GLUT_KEY_UP:    teclas[CIMA]     = 0; break;
        case GLUT_KEY_DOWN:  teclas[BAIXO]    = 0; break;
        case GLUT_KEY_LEFT:  teclas[ESQUERDA] = 0; break;
        case GLUT_KEY_RIGHT: teclas[DIREITA]  = 0; break;
    }
}

void teclaNormalPressionada(unsigned char tecla, int x, int y) {
    (void)x; (void)y;
    if (tecla == ' ') {
        teclas[ESPACO] = 1;
    }
}

void teclaNormalSolta(unsigned char tecla, int x, int y) {
    (void)x; (void)y;
    if (tecla == ' ') {
        teclas[ESPACO] = 0;
    }
}

void atirar(FilaTiro* fi) {
    struct Tiro tiro;
    tiro.cord.x = nave.cord.x;
    tiro.cord.y = nave.cord.y;
    tiro.angulo = nave.angulo;
    insere_FilaTiro(fi, tiro);
}

void atualizar(int valor) {
    int i;
    float velocidade = 0.01f;
    float rotacao = 6.0f;
    (void)valor;

    // Rotação
    if (teclas[ESQUERDA]) {
        nave.angulo += rotacao;
    }
    if (teclas[DIREITA]) {
        nave.angulo -= rotacao;
    }

    float radNave = (nave.angulo + 90.0f) * PI / 180.0f;

    // Movimentação
    if (teclas[CIMA]) {
        nave.cord.x += cosf(radNave) * velocidade;
        nave.cord.y += sinf(radNave) * velocidade;
    }
    if (teclas[BAIXO]) {
        nave.cord.x -= cosf(radNave) * velocidade;
        nave.cord.y -= sinf(radNave) * velocidade;
    }

    // Atirar
    if (teclas[ESPACO]) {
        atirar(filaTiros);
        teclas[ESPACO] = 0;
    }

    // Processamento da fila de tiros
    int qtdTiros = tamanho_FilaTiro(filaTiros);
    for (i = 0; i < qtdTiros; i++) {
        struct Tiro tiro;
        consulta_FilaTiro(filaTiros, &tiro);
        remove_FilaTiro(filaTiros);

        float radTiro = (tiro.angulo + 90.0f) * PI / 180.0f;
        tiro.cord.x += cosf(radTiro) * 0.03f;
        tiro.cord.y += sinf(radTiro) * 0.03f;

        insere_FilaTiro(filaTiros, tiro);
    }

    glutPostRedisplay();
    glutTimerFunc(16, atualizar, 0);
}

void criarJanela(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(TAMANHO_TELA, TAMANHO_TELA);
    glutCreateWindow("Meteoros");
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
}

int main(int argc, char *argv[]) {

    criarJanela(argc, argv);

    filaTiros = cria_FilaTiro();

    glutDisplayFunc(desenha);
    glutSpecialFunc(teclaPressionada);
    glutSpecialUpFunc(teclaSolta);
    glutKeyboardFunc(teclaNormalPressionada);
    glutKeyboardUpFunc(teclaNormalSolta);
    glutTimerFunc(16, atualizar, 0);

    glutMainLoop();

    libera_FilaTiro(filaTiros);

    return 0;
}
