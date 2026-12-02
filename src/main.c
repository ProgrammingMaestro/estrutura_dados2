/**
 * @file estaciona.c
 * @author Juan Carlos (juan.lopes3@estudante.ifms.edu.br)
 * @brief Projeto Final da matéria Estrutura de Dados 2 (2026/2) 
 * @version 0.1
 * @date 2026-12-01
 * 
 * @copyright Copyright (c) 2026
 * 
 */
/*
Comentarios sobre a base de código
Funções da hashtable foram todas retiradas diretamente dos slides das aulas disponiveis no Mooodle
A escolha da arvore é uma AVL balanceada suas funções também retiradas dos slides no Moodle
Por que escolher uma AVL e não uma rubro-negra?
Seu balanceamento rigoroso garante uma altura menor e mais rapidez quando buscar com o menor caminho da raiz até qualquer folha
Isso vem no custo de ter uma inserção e rebalanceamento piores que a Rubro Negra, porem para ESSE CASO, a performance ganha é negligenciavel.
Já a dificuldade de implementação da AVL é bem mais facil que a rubro-negra.
A AVL é mais fácil de acertar e de testar e faz tem o mesmo resultado que a R-N
*/

#include "raylib.h"
//#include "hashtable.h"
//#include "avl.h"

int main(void) {
    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "raylib window");

    Camera2D camera = {0};
    camera.target = (Vector2){ 0.0f, 0.0f };
    camera.offset = (Vector2){ GetRenderWidth()/2.0f, GetRenderHeight()/2.0f };
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;
    
    HideCursor();
    SetTargetFPS(60);
    /*
    Carro *t[100] = {NULL};
    char buf[32];
    float M;

    printf("Criar tabela de Carros com tamanho M (metros): ");

    if (fgets(buf, sizeof(buf), stdin) != NULL) {
        buf[strcspn(buf, "\n")] = '\0';
        M = atof(buf);
        printf("%f metros escolhidos\n", M);
    }

    printf(
        "Inserir Carro\n"
        "Estacionar Carro\n"
        "Remover Carro\n"
    );
    */
    while (!WindowShouldClose()) {
        // Update
        //----------------------------------------------------------------------------------
        float dt = GetFrameTime();
        (void)dt; //evitar -Wunused-variable
        //----------------------------------------------------------------------------------

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();
            ClearBackground(RAYWHITE);

            BeginMode2D(camera);
            
            for (int x = -1000; x <= 1000; x += 50)
                DrawLine(x, -1000, x, 1000, LIGHTGRAY);
            for (int y = -1000; y <= 1000; y += 50)
                DrawLine(-1000, y, 1000, y, LIGHTGRAY);
            
            EndMode2D();

            DrawCircleV(GetMousePosition(), 3.1415, MAROON);
            DrawText(TextFormat("Pos: (%.0f, %.0f)   FPS: %d",
                                camera.target.x, camera.target.y, GetFPS()),
                                10, 10, 20, DARKGRAY);
        EndDrawing();
        //----------------------------------------------------------------------------------
    } 
    CloseWindow();
    return 0;
}
