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
A AVL é mais fácil de fazer e de testar e faz tem o mesmo resultado que a Rubro-Negra
*/

#include <stdlib.h>
#include <string.h>
#include "raylib.h"
//#include "hashtable.h"
//#include "avl.h"

#define MAX_INPUT_CHARS 15

int main(void) {
    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "raylib window");

    Camera2D camera = {0};
    camera.target = (Vector2){ 0.0f, 0.0f };
    camera.offset = (Vector2){ GetRenderWidth()/2.0f, GetRenderHeight()/2.0f };
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;
    
    //texto
    Rectangle textBox = {
        (screenWidth - 300) / 2.0f,
        screenHeight / 2.0f - 30,
        300, 60
    };
    char input[MAX_INPUT_CHARS + 1] = {0};
    int  letterCount = 0;
    bool mouseOnText = false;
    int  framesCounter = 0;
    bool   confirmado = false;
    double M          = 0.0;
    HideCursor();
    SetTargetFPS(60);

    // Esses comentarios (os delimitadores) longos e algumas partes de lógicas eu retirei da documentacao de exemplos da biblioteca RAYLIB
    // https://www.raylib.com/examples.html
    while (!WindowShouldClose()) {
        // Update
        //----------------------------------------------------------------------------------
        if (!confirmado) {
            mouseOnText = CheckCollisionPointRec(GetMousePosition(), textBox);

            if (mouseOnText) {
                SetMouseCursor(MOUSE_CURSOR_IBEAM);

                int key = GetCharPressed();
                while (key > 0) {
                    bool digito = (key >= '0' && key <= '9');
                    bool ponto  = (key == '.' && strchr(input, '.') == NULL);
                    if ((digito || ponto) && letterCount < MAX_INPUT_CHARS) {
                        input[letterCount++] = (char)key;
                        input[letterCount]   = '\0';
                    }
                    key = GetCharPressed();
                }

                if (IsKeyPressed(KEY_BACKSPACE) && letterCount > 0) {
                    input[--letterCount] = '\0';
                }

                framesCounter++;
            } else {
                SetMouseCursor(MOUSE_CURSOR_DEFAULT);
                framesCounter = 0;
            }

            if (IsKeyPressed(KEY_ENTER) && letterCount > 0) {
                M = atof(input);
                if (M > 0.0) confirmado = true;
            }
        }

        //----------------------------------------------------------------------------------

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();
            ClearBackground(RAYWHITE);

            BeginMode2D(camera);
    
            EndMode2D();

            DrawCircleV(GetMousePosition(), 3.1415, MAROON);
                        if (!confirmado) {
                DrawText("Comprimento da via (metros):", 240, 150, 24, DARKGRAY);

                DrawRectangleRec(textBox, LIGHTGRAY);
                DrawRectangleLines((int)textBox.x, (int)textBox.y,
                                   (int)textBox.width, (int)textBox.height,
                                   mouseOnText ? RED : DARKGRAY);
                DrawText(input, (int)textBox.x + 5, (int)textBox.y + 12, 40, MAROON);

                if (mouseOnText && letterCount < MAX_INPUT_CHARS &&
                    ((framesCounter / 20) % 2) == 0) {
                    DrawText("_", (int)textBox.x + 8 + MeasureText(input, 40),
                             (int)textBox.y + 12, 40, MAROON);
                }

                DrawText(TextFormat("%d/%d", letterCount, MAX_INPUT_CHARS),
                         10, 400, 20, DARKGRAY);
                DrawText("Digite o valor e pressione ENTER", 225, 250, 18, GRAY);
            } else {
                int M_cm = (int)(M * 100.0 + 0.5);
                DrawText(TextFormat("Via: %.2f m (%d cm)", M, M_cm),
                         240, 180, 28, DARKGRAY);
                DrawText("Proximo passo: painel do estacionamento",
                         200, 240, 18, GRAY);
            }

        EndDrawing();
        //----------------------------------------------------------------------------------
    } 
    CloseWindow();
    return 0;
}

//funcao na documentacao do RAYLIB
bool IsAnyKeyPressed()
{
    bool keyPressed = false;
    int key = GetKeyPressed();

    if ((key >= 32) && (key <= 126)) keyPressed = true;

    return keyPressed;
}
