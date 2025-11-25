#include "Examples/ExampleGame.h"
#include <iostream>
#include <exception>
#include <Windows.h>

// Suppress Intel driver exceptions (they're internal driver issues, not our code)
LONG WINAPI VectoredExceptionHandler(PEXCEPTION_POINTERS ExceptionInfo) {
    // Intel graphics driver throws internal exceptions that we can safely ignore
    // These are caught and handled by the driver itself
    if (ExceptionInfo->ExceptionRecord->ExceptionCode == 0xc0550001 || 
        ExceptionInfo->ExceptionRecord->ExceptionCode == 0x16c00001) {
        // These are Intel driver internal exceptions, continue execution
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    return EXCEPTION_CONTINUE_SEARCH;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    // Install exception handler to catch Intel driver exceptions
    AddVectoredExceptionHandler(1, VectoredExceptionHandler);
    
    // Allocate console for debugging
    AllocConsole();
    FILE* pCout;
    FILE* pCin;
    FILE* pCerr;
    freopen_s(&pCout, "CONOUT$", "w", stdout);
    freopen_s(&pCin, "CONIN$", "r", stdin);
    freopen_s(&pCerr, "CONOUT$", "w", stderr);
    
    try {
        std::cout << "=== DirectX11 Game Engine ===" << std::endl;
        
        Engine::ExampleGame game;

        if (!game.Initialize(L"DirectX11 Game Engine", 1280, 720)) {
            std::cerr << "Failed to initialize game" << std::endl;
            std::cin.get(); // Wait for user input
            return -1;
        }

        std::cout << "Game initialized successfully. Starting game loop..." << std::endl;
        game.Run();
        game.Shutdown();

        std::cout << "Game shutdown complete." << std::endl;
        std::cin.get(); // Wait for user input before closing console
        
        return 0;
    }
    catch (const std::exception& e) {
        std::cerr << "Exception caught: " << e.what() << std::endl;
        std::cin.get();
        return -1;
    }
    catch (...) {
        std::cerr << "Unknown exception caught" << std::endl;
        std::cin.get();
        return -1;
    }
}

