#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_image.h>
#include <iostream>
#include <format>
#include <chrono>

constexpr const float targetFrameDuration = 1000.0f / 60.0f;
constexpr const int noclipSpeed = 20;
constexpr const int playerSpeed = 5;
constexpr const float splashDelay = 1000.0f;
constexpr const float playerAnimationFrameDuration = 100.0f;
constexpr const float dialogCharDelay = 50.0f;
constexpr const float dialogShowAndHideDelay = 500.0f;
constexpr const float fadeDelay = 1000.0f;
constexpr const int actionScale = 1;

int main(void) {
    bool isOpen = true;

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        isOpen = false;
        std::cerr << SDL_GetError() << '\n';
    }

    if (IMG_Init(IMG_INIT_PNG) == 0) {
        isOpen = false;
        std::cerr << SDL_GetError() << '\n';
    }

    if (TTF_Init() != 0) {
        isOpen = false;
        std::cerr << SDL_GetError() << '\n';
    }

    SDL_Window* window = SDL_CreateWindow("Hugaxyu", 0, 0, 640, 360, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    if (window == nullptr) {
        isOpen = false;
        std::cerr << SDL_GetError() << '\n';
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (renderer == nullptr) {
        isOpen = false;
        std::cerr << SDL_GetError() << '\n';
    }

    if (SDL_RenderSetLogicalSize(renderer, 1920, 1080) != 0) {
        isOpen = false;
        std::cerr << SDL_GetError() << '\n';
    }

    if (SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND) != 0) {
        isOpen = false;
        std::cerr << SDL_GetError() << '\n';
    }

    SDL_Event event = {};
    SDL_Rect camera = { 0, 0, 1920, 1080 };

    float splashTimer = 0.0f;
    bool isSplash = true;
    SDL_Rect splashSourceRect = { 0, 0, 1055, 224 };
    SDL_Rect splashRect = { 432, 428, 1055, 224 };
    SDL_Texture* splashTexture = IMG_LoadTexture(renderer, "./splash.png");
    if (splashTexture == nullptr) {
        isOpen = false;
        std::cerr << SDL_GetError() << '\n';
    }

    SDL_Texture* carsTexture = IMG_LoadTexture(renderer, "./cars.png");
    if (carsTexture == nullptr) {
        isOpen = false;
        std::cerr << SDL_GetError() << '\n';
    }

    TTF_Font* font = TTF_OpenFont("./font.ttf", 30);
    if (font == nullptr) {
        isOpen = false;
        std::cerr << SDL_GetError() << '\n';
    }

    SDL_Rect textFpsRect = { 10, 10, 0, 0 };
    SDL_Color textFpsColor = { 255, 0, 0, 255 };
    SDL_Texture* textTexture = nullptr;

    std::chrono::time_point<std::chrono::high_resolution_clock> lastFrameTime = std::chrono::high_resolution_clock::now();
    std::chrono::time_point<std::chrono::high_resolution_clock> lastFpsUpdateTime = lastFrameTime;
    Uint64 frameCounter = 0;
    Uint64 currentFps = 0;

    bool isShowFps = true;

    Uint8 trigger = 0;

    Uint8 location = 0;
    SDL_Rect locationSourceRect = { 0, 0, 4096, 1410 };
    SDL_Rect locationRect = { 0, 0, 4096, 1410 };
    SDL_Texture* locationTexture = IMG_LoadTexture(renderer, "./locations.png");
    if (locationTexture == nullptr) {
        isOpen = false;
        std::cerr << SDL_GetError() << '\n';
    }

    bool isPlayerMoving = true;
    bool isNoclip = false;
    float playerAnimationTimer = 0.0f;
    Uint8 playerCurrentAnimationFrame = 0;
    SDL_Rect playerSourceRect = { 96, 193, 92, 172 };
    SDL_Rect playerRect = { 2181, 875, 92, 172 };
    SDL_Texture* playerTexture = IMG_LoadTexture(renderer, "./player.png");
    if (playerTexture == nullptr) {
        isOpen = false;
        std::cerr << SDL_GetError() << '\n';
    }

    Uint8 action = 0;
    SDL_Rect actionSourceRect = { 0, 0, 266, 259 };
    SDL_Rect actionRect = { 1361, 865, 266 / 3, 259 / 3};
    SDL_Texture* actionTexture = IMG_LoadTexture(renderer, "./action.png");
    if (actionTexture == nullptr) {
        isOpen = false;
        std::cerr << SDL_GetError() << '\n';
    }

    Uint32 dialogCharIndex = 1;
    float dialogCharTimer = 0.0f;
    float dialogShowAndHideTimer = 0.0f;
    std::string dialogTitle = "DEV";
    std::string dialogText = "Вы играете в демо версию игры админ функции F1-F6 взаимодействие кнопка E. Я забыл сюжет поэтому Антон напиши мне его";
    SDL_Rect dialogRect = { 320, 1920, 1280, 300 };
    bool isDialog = true;

    bool isTakeEnergy = false;
    bool isShopWorkerSmoking = false;

    SDL_Rect itemSourceRect = { 0, 0, 15, 37 };
    SDL_Rect itemRect = { 2916, 628, 15, 37 };
    SDL_Texture* itemTexture = IMG_LoadTexture(renderer, "./items.png");
    if (itemTexture == nullptr) {
        isOpen = false;
        std::cerr << SDL_GetError() << '\n';
    }

    bool isFade = true;
    float fadeTimer = 0.0f;
    bool isPause = false;

    while (isOpen == true) {
        std::chrono::time_point<std::chrono::high_resolution_clock> currentTime = std::chrono::high_resolution_clock::now();
        const float deltaTime = std::chrono::duration<float, std::milli>(currentTime - lastFrameTime).count();

        if (deltaTime < targetFrameDuration) {
            SDL_Delay(targetFrameDuration - deltaTime);
            continue;
        }

        lastFrameTime = currentTime;
        frameCounter = frameCounter + 1;

        if (isPause == false) {
            if (isSplash == true) {
                splashTimer = splashTimer + deltaTime;
                float progress = 255 - (255 * splashTimer / splashDelay);
                if (progress < 0) {
                    isSplash = false;
                }

                SDL_SetTextureAlphaMod(splashTexture, progress);
            } else {
                splashTimer = 0;
            }

            if (isSplash == false) {
                if (std::chrono::duration<float>(currentTime - lastFpsUpdateTime).count() >= 1.0f) {
                    currentFps = frameCounter;
                    frameCounter = 0;
                    lastFpsUpdateTime = currentTime;
                }

                playerAnimationTimer = playerAnimationTimer + deltaTime;
                if (playerAnimationTimer >= playerAnimationFrameDuration) {
                    playerAnimationTimer = 0.0f;
                    playerCurrentAnimationFrame = (playerCurrentAnimationFrame + 1) % 3;
                }

                if (isDialog == true) {
                    if (dialogShowAndHideTimer < dialogShowAndHideDelay) {
                        dialogShowAndHideTimer = dialogShowAndHideTimer + deltaTime;
                        
                        float progress = dialogShowAndHideTimer / dialogShowAndHideDelay;
                        dialogRect.y = 1920 - (1920 - 720) * progress;
                        
                        if (dialogRect.y < 720) {
                            dialogRect.y = 720;
                        }
                    } else {
                        dialogCharTimer = dialogCharTimer + deltaTime;
                        if (dialogCharTimer >= dialogCharDelay) {
                            dialogCharTimer = 0.0f;
                            if (dialogCharIndex < dialogText.length()) {
                                dialogCharIndex = dialogCharIndex + 1;
                            }
                        }
                    }
                } else {
                    if (dialogShowAndHideTimer > 0) {
                        dialogShowAndHideTimer = dialogShowAndHideTimer - deltaTime;
                        if (dialogShowAndHideTimer < 0) {
                            dialogShowAndHideTimer = 0;
                        }
                        
                        float progress = dialogShowAndHideTimer / dialogShowAndHideDelay;
                        dialogRect.y = 720 + (1920 - 720) * (1.0f - progress);
                        
                        if (dialogRect.y > 1920) {
                            dialogRect.y = 1920;
                        }
                    } else {
                        dialogCharIndex = 1;
                    }
                }

                if (isNoclip == false && isPlayerMoving == true) {
                    if (location == 0 && playerRect.y <= 930) {
                        if (playerRect.x >= 3536 && playerRect.x <= 3711) {
                            action = 1;
                            actionSourceRect = { 266, 0, 266, 259 };
                            actionRect = { 3625, 849, actionSourceRect.w / 3, actionSourceRect.h / 3 };
                        } else if (playerRect.x >= 2586 && playerRect.x <= 3351) { 
                            actionSourceRect = { 0, 0, 266, 259 };
                            actionRect = { 2940, 812, actionSourceRect.w / 2, actionSourceRect.h / 2 };
                        } else if (playerRect.x >= 2101 && playerRect.x <= 2286) {
                            action = 7;
                            actionSourceRect = { 266, 0, 266, 259 };
                            actionRect = { 2183, 849, actionSourceRect.w / 3, actionSourceRect.h / 3 };
                        } else if (playerRect.x >= 1261 && playerRect.x <= 1446) {
                            actionSourceRect = { 0, 0, 266, 259 };
                            actionRect = { 1363, 849, actionSourceRect.w / 3, actionSourceRect.h / 3 };
                        } else if (playerRect.x >= 41 && playerRect.x <= 231) {
                            actionSourceRect = { 0, 0, 266, 259 };
                            actionRect = { 135, 849, actionSourceRect.w / 3, actionSourceRect.h / 3 };
                        } else {
                            action = 0;
                            actionRect = { 0, 0, actionSourceRect.w, actionSourceRect.h };
                        }
                    } else if (location == 1 && playerRect.y <= 930) {
                        if (playerRect.x >= 2750 && playerRect.x <= 2925) {
                            action = 10;
                            actionSourceRect = { 549, 0, 266, 259 };
                            actionRect = { 2824, 807, actionSourceRect.w / 3, actionSourceRect.h / 3 };
                        } else if (playerRect.x >= 2405 && playerRect.x <= 2710) {
                            action = 3;
                            actionSourceRect = { 266, 0, 266, 259 };
                            actionRect = { 2563, 867, actionSourceRect.w / 3, actionSourceRect.h / 3 };
                        } else if (playerRect.x >= 450 && playerRect.x <= 635) {
                            actionSourceRect = { 0, 0, 266, 259 };
                            actionRect = { 549, 849, actionSourceRect.w / 3, actionSourceRect.h / 3 };
                        } else if (playerRect.x >= 0 && playerRect.x <= 320) {
                            action = 9;
                            actionSourceRect = { 549, 0, 266, 259 };
                            actionRect = { 167, 834, actionSourceRect.w / 3, actionSourceRect.h / 3 };
                        } else {
                            action = 0;
                            actionRect = { 0, 0, actionSourceRect.w, actionSourceRect.h };
                        }
                    } else if (location == 2 && playerRect.y <= 930) {
                        if (playerRect.x >= 3929 && playerRect.x <= locationRect.w) {
                            actionSourceRect = { 0, 0, 266, 259 };
                            actionRect = { 4011, 834, actionSourceRect.w / 3, actionSourceRect.h / 3 };
                        } else if (playerRect.x >= 2544 && playerRect.x <= 2724) {
                            actionSourceRect = { 0, 0, 266, 259 };
                            actionRect = { 2632, 845, actionSourceRect.w / 3, actionSourceRect.h / 3 };
                        } else if (playerRect.x >= 1804 && playerRect.x <= 1999) {
                            action = 5;
                            actionSourceRect = { 266, 0, 266, 259 };
                            actionRect = { 1903, 845, actionSourceRect.w / 3, actionSourceRect.h / 3 };
                        } else if (playerRect.x >= 1104 && playerRect.x <= 1289) {
                            actionSourceRect = { 0, 0, 266, 259 };
                            actionRect = { 1198, 845, actionSourceRect.w / 3, actionSourceRect.h / 3 };
                        } else if (playerRect.x >= 254 && playerRect.x <= 454) {
                            actionSourceRect = { 0, 0, 266, 259 };
                            actionRect = { 363, 845, actionSourceRect.w / 3, actionSourceRect.h / 3 };
                        } else {
                            action = 0;
                            actionRect = { 0, 0, actionSourceRect.w, actionSourceRect.h };
                        }
                    } else if (location == 3 && playerRect.y <= 775) {
                        if (playerRect.x >= 3881 && playerRect.x <= 4006) {
                            actionSourceRect = { 0, 0, 266, 259 };
                            actionRect = { 3982, 720, actionSourceRect.w / 3, actionSourceRect.h / 3 };
                        } else if (playerRect.x >= 3431 && playerRect.x <= 3691) {
                            action = 8;
                            actionSourceRect = { 549, 0, 266, 259 };
                            actionRect = { 3634, 695, actionSourceRect.w / 3, actionSourceRect.h / 3 };
                        } else if (playerRect.x >= 3036 && playerRect.x <= 3216) {
                            action = 2;
                            actionSourceRect = { 266, 0, 266, 259 };
                            actionRect = { 3128, 705, actionSourceRect.w / 3, actionSourceRect.h / 3 };
                        } else {
                            action = 0;
                            actionRect = { 0, 0, actionSourceRect.w, actionSourceRect.h };
                        }
                    } else if (location == 4 && playerRect.y <= 685) {
                        if (playerRect.x >= 3301 && playerRect.x <= 3591) {
                            actionSourceRect = { 549, 0, 266, 259 };
                            actionRect = { 3482, 571, actionSourceRect.w / 3, actionSourceRect.h / 3 };
                        } else if (playerRect.x >= 3001 && playerRect.x <= 3261) {
                            action = 4;
                            actionSourceRect = { 266, 0, 266, 259 };
                            actionRect = { 3118, 649, actionSourceRect.w / 3, actionSourceRect.h / 3 };
                        } else if (playerRect.x >= 2766 && playerRect.x <= 2986) {
                            action = 11;
                            actionSourceRect = { 549, 0, 266, 259 };
                            actionRect = { 2865, 633, actionSourceRect.w / 3, actionSourceRect.h / 3 };
                        } else if (playerRect.x >= 2621 && playerRect.x <= 2776) {
                            action = 12;
                            actionSourceRect = { 549, 0, 266, 259 };
                            actionRect = { 2695, 633, actionSourceRect.w / 3, actionSourceRect.h / 3 };
                        } else {
                            action = 0;
                            actionRect = { 0, 0, actionSourceRect.w, actionSourceRect.h };
                        }
                    } else if (location == 5 && playerRect.y <= 790) {
                        if (playerRect.x >= 2050 && playerRect.x <= 2440) {
                            actionSourceRect = { 549, 0, 266, 259 };
                            actionRect = { 2242, 658, actionSourceRect.w / 3, actionSourceRect.h / 3 };
                        } else if (playerRect.x >= 1820 && playerRect.x <= 1995) {
                            action = 6;
                            actionSourceRect = { 266, 0, 266, 259 };
                            actionRect = { 1913, 684, actionSourceRect.w / 3, actionSourceRect.h / 3 };
                        } else if (playerRect.x >= 1445 && playerRect.x <= 1775) {
                            actionSourceRect = { 549, 0, 266, 259 };
                            actionRect = { 1586, 672, actionSourceRect.w / 3, actionSourceRect.h / 3 };
                        } else if (playerRect.x >= 1350 && playerRect.x <= 1425) {
                            actionSourceRect = { 0, 0, 266, 259 };
                            actionRect = { 1347, 678, actionSourceRect.w / 3, actionSourceRect.h / 3 };
                        } else {
                            action = 0;
                            actionRect = { 0, 0, actionSourceRect.w, actionSourceRect.h };
                        }
                    } else {
                        action = 0;
                        actionRect = { 0, 0, actionSourceRect.w, actionSourceRect.h };
                    }
                }
            }

            if (isSplash == false && dialogRect.y != 720) {
                const Uint8* keyboardState = SDL_GetKeyboardState(nullptr);
                if (keyboardState[SDL_SCANCODE_A] == true) {
                    isPlayerMoving = true;

                    if (isNoclip == true) {
                        camera.x = camera.x - noclipSpeed;
                    } else {
                        if (location == 0 && playerRect.x <= 0) {
                            isFade = true;
                            location = 2;
                            locationSourceRect = { 0, 2820, 4096, 1410 };
                            playerRect.x = locationRect.w - playerRect.w;
                        } else if (location == 2 && playerRect.x <= 0) {
                            isFade = true;
                            location = 1;
                            locationSourceRect = { 0, 1410, 4096, 1410 };
                            playerRect.x = locationRect.w - playerRect.w;
                        } else if (location == 1 && playerRect.x <= 0) {
                            isFade = true;
                            location = 0;
                            locationSourceRect = { 0, 0, 4096, 1410 };
                            playerRect.x = locationRect.w - playerRect.w;
                        } else if (location == 3 && playerRect.x <= 3036) {
                            playerSourceRect = { 390, 194, 92, 175 };
                        } else if (location == 4 && playerRect.x <= 2496) {
                            playerSourceRect = { 390, 194, 92, 175 };
                        } else if (location == 5 && playerRect.x <= 1350) {
                            playerSourceRect = { 390, 194, 92, 175 };
                        } else {
                            playerRect.x = playerRect.x - playerSpeed;

                            if (playerCurrentAnimationFrame == 0) {
                                playerSourceRect = { 484, 192, 92, 175 };
                            } else if (playerCurrentAnimationFrame == 1) {
                                playerSourceRect = { 390, 194, 92, 175 };
                            } else if (playerCurrentAnimationFrame == 2) {
                                playerSourceRect = { 295, 197, 92, 175 };
                            }
                        }
                    }
                } else if (keyboardState[SDL_SCANCODE_D] == true) {
                    isPlayerMoving = true;

                    if (isNoclip == true) {
                        camera.x = camera.x + noclipSpeed;
                    } else {
                        if (location == 0 && playerRect.x >= locationRect.w - playerRect.w) {
                            isFade = true;
                            location = 1;
                            locationSourceRect = { 0, 1410, 4096, 1410 };
                            playerRect.x = 0;
                        } else if (location == 1 && playerRect.x >= locationRect.w - playerRect.w) {
                            isFade = true;
                            location = 2;
                            locationSourceRect = { 0, 2820, 4096, 1410 };
                            playerRect.x = 0;
                        } else if (location == 2 && playerRect.x >= locationRect.w - playerRect.w) {
                            isFade = true;
                            location = 0;
                            locationSourceRect = { 0, 0, 4096, 1410 };
                            playerRect.x = 0;
                        } else if (location == 3 && playerRect.x >= locationRect.w - playerRect.w) {
                            playerSourceRect = { 393, 0, 92, 177 };
                        } else if (location == 4 && playerRect.x >= 3591) {
                            playerSourceRect = { 393, 0, 92, 177 };
                        } else if (location == 5 && playerRect.x >= 2450) {
                            playerSourceRect = { 393, 0, 92, 177 };
                        } else {
                            playerRect.x = playerRect.x + playerSpeed;

                            if (playerCurrentAnimationFrame == 0) {
                                playerSourceRect = { 296, 0, 92, 175 };
                            } else if (playerCurrentAnimationFrame == 1) {
                                playerSourceRect = { 393, 0, 92, 177 };
                            } else if (playerCurrentAnimationFrame == 2) {
                                playerSourceRect = { 490, 0, 92, 175 };
                            }
                        }
                    }
                } else if (keyboardState[SDL_SCANCODE_W] == true) {
                    isPlayerMoving = true;

                    if (isNoclip == true) {
                        camera.y = camera.y - noclipSpeed;
                    } else {
                        if (location == 3 && playerRect.y <= 725) {
                            playerSourceRect = { 100, 0, 92, 177 };
                        } else if (location == 4 && playerRect.y <= 640) {
                            playerSourceRect = { 100, 0, 92, 177 };
                        } else if (location == 5 && playerRect.y <= 745) {
                            playerSourceRect = { 100, 0, 92, 177 };
                        } else if (location != 3 && location != 4 && location != 5 && playerRect.y <= 865) {
                            playerSourceRect = { 100, 0, 92, 177 };
                        } else {
                            playerRect.y = playerRect.y - playerSpeed;

                            if (playerCurrentAnimationFrame == 0) {
                                playerSourceRect = { 0, 0, 92, 177 };
                            } else if (playerCurrentAnimationFrame == 1) {
                                playerSourceRect = { 100, 0, 92, 177 };
                            } else if (playerCurrentAnimationFrame == 2) {
                                playerSourceRect = { 196, 0, 92, 177 };
                            }
                        }
                    }
                } else if (keyboardState[SDL_SCANCODE_S] == true) {
                    isPlayerMoving = true;

                    if (isNoclip == true) {
                        camera.y = camera.y + noclipSpeed;
                    } else {
                        if (playerRect.y >= locationRect.h - playerRect.h) {
                            playerSourceRect = { 96, 193, 92, 172 };
                        } else if (location == 3 && playerRect.y >= 815) {
                            playerSourceRect = { 96, 193, 92, 172 };
                        } else if (location == 4 && playerRect.y >= 725) {
                            playerSourceRect = { 96, 193, 92, 172 };
                        } else if (location == 5 && playerRect.y >= 830) {
                            playerSourceRect = { 96, 193, 92, 172 };
                        } else {
                            playerRect.y = playerRect.y + playerSpeed;

                            if (playerCurrentAnimationFrame == 0) {
                                playerSourceRect = { 0, 192, 92, 177 };
                            } else if (playerCurrentAnimationFrame == 1) {
                                playerSourceRect = { 96, 193, 92, 172 };
                            } else if (playerCurrentAnimationFrame == 2) {
                                playerSourceRect = { 196, 192, 92, 177 };
                            }
                        }
                    }
                } else {
                    playerAnimationTimer = 0.0f;
                    playerCurrentAnimationFrame = 0;
                }
            }

            if (isPlayerMoving == true) {
                if (isNoclip == false) {
                    camera.x = (playerRect.x + playerRect.w / 2) - camera.w / 2;
                    camera.y = (playerRect.y + playerRect.h / 2) - camera.h / 2;
                }

                if (camera.x < 0) { 
                    camera.x = 0;
                } else if (camera.x > locationRect.w - camera.w) {
                    camera.x = locationRect.w - camera.w;
                }
                
                if (camera.y < 0) {
                    camera.y = 0;
                } else if (camera.y > locationRect.h - camera.h) {
                    camera.y = locationRect.h - camera.h;
                }
            }
        }

        while (SDL_PollEvent(&event) != 0) {
            if (event.type == SDL_QUIT) {
                isOpen = false;
            } else if (event.type == SDL_MOUSEBUTTONDOWN) {
                if (event.button.button == SDL_BUTTON_LEFT) {
                    if (dialogRect.y != 1920) {
                        if (dialogCharIndex != dialogText.length()) {
                            dialogCharIndex = dialogText.length();
                        } else {
                            isDialog = false;
                        }
                    }
                }
            } else if (event.type == SDL_KEYUP) {
                if (event.key.keysym.sym == SDLK_F1) {
                    isShowFps = !isShowFps;
                } else if (event.key.keysym.sym == SDLK_F2) {
                    isNoclip = !isNoclip;
                } else if (event.key.keysym.sym == SDLK_F3) {
                    isDialog = !isDialog;
                } else if (event.key.keysym.sym == SDLK_F4) {
                    isSplash = true;
                } else if (event.key.keysym.sym == SDLK_F5) {
                    isFade = true;
                } else if (event.key.keysym.sym == SDLK_F6) {
                    std::cout << "--------------" << '\n';
                    std::cout << "X: " << playerRect.x << '\n';
                    std::cout << "Y: " << playerRect.y << '\n';
                    std::cout << "LOCATION: " << std::to_string(location) << '\n';
                    std::cout << "ACTION: " << std::to_string(action) << '\n';
                    std::cout << "IS_TAKE_ENERGY: " << isTakeEnergy << '\n';
                    std::cout << "IS_SHOP_WORKER_SMOKING: " << isShopWorkerSmoking << '\n';
                } else if (isPause == false && isNoclip == false) {
                    if (event.key.keysym.sym == SDLK_a) {
                        isPlayerMoving = false;
                        playerSourceRect = { 390, 194, 92, 175 };
                    } else if (event.key.keysym.sym == SDLK_d) {
                        isPlayerMoving = false;
                        playerSourceRect = { 393, 0, 92, 177 };
                    } else if (event.key.keysym.sym == SDLK_w) {
                        isPlayerMoving = false;
                        playerSourceRect = { 100, 0, 92, 177 };
                    } else if (event.key.keysym.sym == SDLK_s) {
                        isPlayerMoving = false;
                        playerSourceRect = { 96, 193, 92, 172 };
                    } else if (isFade == false && isNoclip == false && isDialog == false  && event.key.keysym.sym == SDLK_e) {
                        if (action == 1) {
                            isFade = true;
                            location = 3;
                            locationSourceRect = { 0, 4230, 4096, 1410 };
                            playerSourceRect = { 96, 193, 92, 172 };
                            playerRect.x = 3126;
                            playerRect.y = 735;
                            isPlayerMoving = true;
                        } else if (action == 2) {
                            isFade = true;
                            location = 0;
                            locationSourceRect = { 0, 0, 4096, 1410 };
                            playerSourceRect = { 96, 193, 92, 172 };
                            playerRect.x = 3631;
                            playerRect.y = 890;
                            isPlayerMoving = true;
                        } else if (action == 3) {
                            if (isShopWorkerSmoking == false) {
                                isFade = true;
                                location = 4;
                                locationSourceRect = { 0, 5778, 4096, 1410 };
                                playerSourceRect = { 96, 193, 92, 172 };
                                playerRect.x = 3121;
                                playerRect.y = 650;
                                isPlayerMoving = true;
                            } else {
                                isDialog = true;
                                dialogTitle = "Антон";
                                dialogText = "Закрыто.";
                            }
                        } else if (action == 4) {
                            isFade = true;
                            location = 1;
                            locationSourceRect = { 0, 1410, 4096, 1410 };
                            playerSourceRect = { 96, 193, 92, 172 };
                            playerRect.x = 2560;
                            playerRect.y = 890;
                            isPlayerMoving = true;
                        } else if (action == 5) {
                            isFade = true;
                            location = 5;
                            locationSourceRect = { 0, 7200, 4096, 1410 };
                            playerSourceRect = { 96, 193, 92, 172 };
                            playerRect.x = 1910;
                            playerRect.y = 755;
                            isPlayerMoving = true;
                        } else if (action == 6) {
                            isFade = true;
                            location = 2;
                            locationSourceRect = { 0, 2820, 4096, 1410 };
                            playerSourceRect = { 96, 193, 92, 172 };
                            playerRect.x = 1899;
                            playerRect.y = 880;
                            isPlayerMoving = true;
                        } else if (action == 7) {
                            isDialog = true;
                            dialogTitle = "Антон";
                            dialogText = "Я не могу пойти домой потому-что я еще не купил энергос.";
                        } else if (action == 8) {
                            isDialog = true;
                            dialogTitle = "Антон";
                            dialogText = "Я не думаю что сейчас мне это нужно.";
                        } else if (action == 9) {
                            isDialog = true;
                            dialogTitle = "Антон";
                            dialogText = "На стене написано 'Денис лох'.";
                        } else if (action == 10) {
                            isDialog = true;
                            dialogTitle = "Антон";
                            dialogText = "Жители сообщают о странных происшествиях, связанных с популярным шаурмечником, где несколько посетителей исчезли без вести. Владелец заведения не прокомментировал ситуацию.";
                        } else if (action == 11) {
                            isTakeEnergy = !isTakeEnergy;
                        } else if (action == 12) {
                            isDialog = true;
                            dialogTitle = "Антон";
                            dialogText = "Я не хочу чипсов";
                        }

                        action = 0;
                    }
                }
            } else if (event.type == SDL_WINDOWEVENT) {
                if (event.window.event == SDL_WINDOWEVENT_FOCUS_GAINED) {
                    isPause = false;
                } else if (event.window.event == SDL_WINDOWEVENT_FOCUS_LOST) {
                    isPause = true;
                }
            }
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        if (isSplash == true) {
            SDL_RenderCopy(renderer, splashTexture, &splashSourceRect, &splashRect);
        } else {
            const SDL_Rect renderLocationRect = { locationRect.x - camera.x, locationRect.y - camera.y, locationRect.w, locationRect.h };
            SDL_RenderCopy(renderer, locationTexture, &locationSourceRect, &renderLocationRect);

            if (location == 4) {
                if (isTakeEnergy == false) {
                    constexpr const SDL_Rect itemSourceRect = { 0, 0, 15, 37 };
                    const SDL_Rect renderItemRect = { 2916 - camera.x, 628 - camera.y, 15, 37 };
                    SDL_RenderCopy(renderer, itemTexture, &itemSourceRect, &renderItemRect);
                }

                if (isShopWorkerSmoking == false) {
                    constexpr SDL_Rect NPCSourceRect = { 95, 560, 94, 119 };
                    const SDL_Rect renderNPCRect = { 3446 - camera.x, 548 - camera.y, NPCSourceRect.w, NPCSourceRect.h };

                    SDL_RenderCopy(renderer, playerTexture, &NPCSourceRect, &renderNPCRect);
                }
            }

            const SDL_Rect renderActionRect = { actionRect.x - camera.x, actionRect.y - camera.y, actionRect.w, actionRect.h };
            SDL_RenderCopy(renderer, actionTexture, &actionSourceRect, &renderActionRect);

            SDL_Rect NPCSourceRect = {};
            SDL_Rect renderNPCRect = {};

            if (location == 1) {
                if (isShopWorkerSmoking == true) {
                    NPCSourceRect = { 95, 560, 94, 174 };
                    renderNPCRect = { 2368 - camera.x, 898 - camera.y, NPCSourceRect.w, NPCSourceRect.h };
                }
            }

            const SDL_Rect renderPlayerRect = { playerRect.x - camera.x, playerRect.y - camera.y, playerRect.w, playerRect.h };
            if (renderPlayerRect.y >= renderNPCRect.y) {
                SDL_RenderCopy(renderer, playerTexture, &NPCSourceRect, &renderNPCRect);
                SDL_RenderCopy(renderer, playerTexture, &playerSourceRect, &renderPlayerRect);
            } else {
                SDL_RenderCopy(renderer, playerTexture, &playerSourceRect, &renderPlayerRect);
                SDL_RenderCopy(renderer, playerTexture, &NPCSourceRect, &renderNPCRect);
            }

            if (dialogRect.y != 1920) {
                SDL_SetRenderDrawColor(renderer, 67, 67, 65, 255);
                SDL_RenderFillRect(renderer, &dialogRect);

                {
                    const SDL_Rect rect = { dialogRect.x + 5, dialogRect.y + 5, dialogRect.w - 10, dialogRect.h - 25 };
                    SDL_SetRenderDrawColor(renderer, 92, 92, 92, 255);
                    SDL_RenderFillRect(renderer, &rect);
                }
                {
                    constexpr const SDL_Color color = { 255, 255, 255, 255 };

                    SDL_Surface* surface = TTF_RenderUTF8_Solid_Wrapped(font, dialogTitle.c_str(), color, dialogRect.w - 30);
                    if (surface == nullptr) {
                        isOpen = false;
                        std::cerr << SDL_GetError() << '\n';
                    }

                    textTexture = SDL_CreateTextureFromSurface(renderer, surface);
                    if (textTexture == nullptr) {
                        isOpen = false;
                        std::cerr << SDL_GetError() << '\n';
                    }

                    const SDL_Rect rect = { dialogRect.x + 30, dialogRect.y + 30, surface->w, surface->h };
                    SDL_FreeSurface(surface);
                    SDL_RenderCopy(renderer, textTexture, nullptr, &rect);
                }
                {
                    constexpr const SDL_Color color = { 200, 200, 200, 255 };

                    SDL_Surface* surface = TTF_RenderUTF8_Solid_Wrapped(font, dialogText.substr(0, dialogCharIndex).c_str(), color, dialogRect.w - 30);
                    if (surface == nullptr) {
                        isOpen = false;
                        std::cerr << SDL_GetError() << '\n';
                    }

                    textTexture = SDL_CreateTextureFromSurface(renderer, surface);
                    if (textTexture == nullptr) {
                        isOpen = false;
                        std::cerr << SDL_GetError() << '\n';
                    }

                    const SDL_Rect rect = { dialogRect.x + 30, dialogRect.y + 90, surface->w, surface->h };
                    SDL_FreeSurface(surface);
                    SDL_RenderCopy(renderer, textTexture, nullptr, &rect);
                }
            }

            if (isFade == true) {
                fadeTimer = fadeTimer + deltaTime;
                float progress = 255 - (255 * fadeTimer / fadeDelay);
                if (progress < 0) {
                    isFade = false;
                }

                constexpr const SDL_Rect rect = { 0, 0, 1920, 1080 };
                SDL_SetRenderDrawColor(renderer, 0, 0, 0, progress);
                SDL_RenderFillRect(renderer, &rect);
            } else {
                fadeTimer = 0;
            }

            if (isShowFps == true) {
                if (currentFps >= 60) {
                    textFpsColor = { 0, 255, 0, 255 };
                } else if (currentFps >= 30) {
                    textFpsColor = { 255, 255, 0, 255 };
                } else if (currentFps >= 0) {
                    textFpsColor = { 255, 0, 0, 255 };
                }

                SDL_Surface* surface = TTF_RenderText_Solid(font, std::format("{} FPS", currentFps).c_str(), textFpsColor);
                if (surface == nullptr) {
                    isOpen = false;
                    std::cerr << SDL_GetError() << '\n';
                }

                textTexture = SDL_CreateTextureFromSurface(renderer, surface);
                if (textTexture == nullptr) {
                    isOpen = false;
                    std::cerr << SDL_GetError() << '\n';
                }

                textFpsRect.w = surface->w;
                textFpsRect.h = surface->h;
                SDL_FreeSurface(surface);
                SDL_RenderCopy(renderer, textTexture, nullptr, &textFpsRect);
            }
        }

        SDL_RenderPresent(renderer);
    }

    SDL_DestroyTexture(carsTexture);
    SDL_DestroyTexture(itemTexture);
    SDL_DestroyTexture(actionTexture);
    SDL_DestroyTexture(playerTexture);
    SDL_DestroyTexture(locationTexture);
    SDL_DestroyTexture(textTexture);
    TTF_CloseFont(font);
    SDL_DestroyTexture(splashTexture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_Quit();
    IMG_Quit();
    SDL_Quit();
    return 0;
}
