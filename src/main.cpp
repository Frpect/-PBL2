#include "BaseObject.h"
#include "LoginState.h"
#include "FunctionState.h"
#include "MenuService.h"
#include "MenuRepo.h"
#include "OrderService.h"
#include "OrderRepo.h"
#include "AuthService.h"
#include "UserRepo.h"
#include "ReportService.h"
#include "TableService.h"
#include "TableRepo.h"
#include "State.h"
BaseObject BG;
bool InitData()
{
    bool success=true;
    int ret =SDL_Init(SDL_INIT_VIDEO);
    if(ret<0) return false;
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY,"1");
    if (TTF_Init() == -1) {
        std::cerr << "TTF_Init failed: " << TTF_GetError() << std::endl;
        return false;
    }
    // Enable UTF-8 support for text input
    SDL_SetHint(SDL_HINT_IME_INTERNAL_EDITING, "1");
    window = SDL_CreateWindow("TEST",
                                SDL_WINDOWPOS_UNDEFINED, 
                                SDL_WINDOWPOS_UNDEFINED,
                                SCREEN_WIDTH,SCREEN_HEIGHT,
                                SDL_WINDOW_SHOWN);
    if(window ==nullptr) success=false;
    else { 
        screen = SDL_CreateRenderer(window,-1,SDL_RENDERER_ACCELERATED);
        if(screen==nullptr)  success=false;
        else
        {
            SDL_SetRenderDrawColor(screen,255,255,255,255);
            int imgFlags= IMG_INIT_PNG;
            if(!(IMG_Init(imgFlags) & imgFlags))
            {
                success=false;
            }
        }
    }
    return success;
}
bool loadBG()
{
    bool ret=BG.loadImg("assets/img/HomeTab.png",screen);
    if(ret==false)
    {
        std::cout<<"HONG BG";
        return false;
    }
    return true;
}
void close()
{
    BG.free();
    SDL_DestroyRenderer(screen);
    screen=nullptr;
    SDL_DestroyWindow(window);
    window=nullptr;
    IMG_Quit();
    SDL_Quit();
}

//Flags
bool needRender=true;
int main(int, char**) {
    if(InitData()==false) return -1;
    if(loadBG()==false) return -1;
    // Open font after TTF_Init
    font = TTF_OpenFont("assets/font/Montserrat.ttf", 28);
    if (!font) {
        std::cerr << "Failed to open font: " << TTF_GetError() << std::endl;
        // non-fatal for now; text won't render
    }

    // Create and load MenuService
    MenuService menuService;
    Repo::MenuRepo menuRepo(menuService);
    bool loadedMenu = menuRepo.load();
    if (!loadedMenu) {
        std::cerr << "[main] Warning: Failed to load menu from data/menu.txt" << std::endl;
        // Add sample data if file doesn't exist
        menuService.themMon("Hamburger", 50000, "Hamburger bo pho mai");
        menuService.themMon("Pizza", 120000, "Pizza hai san");
        menuService.themMon("Khoai tay chien", 25000, "Khoai tay chien gion");
    } else {
        std::cout << "[main] Loaded menu from data/menu.txt" << std::endl;
        auto allMon = menuService.getDanhSachMon();
        std::cout << "[main] Total menu items: " << allMon.size() << std::endl;
        for (const auto& m : allMon) {
            std::cout << "  - " << m.id << ": " << m.tenMon << " (" << m.gia << ")" << std::endl;
        }
    }
    
    // Create and load OrderService
    OrderService orderService;
    orderService.setMenuService(&menuService); // Set MenuService reference
    Repo::OrderRepo orderRepo(orderService, &menuService, "data");
    bool loadedOrders = orderRepo.load();
    if (loadedOrders) {
        std::cout << "[main] Loaded orders from data/orders.txt" << std::endl;
    } else {
        std::cout << "[main] No existing orders found, starting fresh" << std::endl;
    }
    orderService.setOrderRepo(&orderRepo);  // Enable auto-save
    
    // Create and load AuthService
    AuthService authService;
    Repo::UserRepo userRepo(authService, "data");
    bool loadedUsers = userRepo.load();
    if (loadedUsers) {
        std::cout << "[main] Loaded users from data/users.txt" << std::endl;
    } else {
        std::cout << "[main] No existing users found, starting fresh" << std::endl;
    }
    
    // Create ReportService
    ReportService reportService;
    
    // Create TableService (initializes 25 tables + 1 takeaway)
    TableService tableService;
    Repo::TableRepo tableRepo(tableService, "data");
    bool loadedTables = tableRepo.load();
    if (loadedTables) {
        std::cout << "[main] Loaded tables from data/tables.txt" << std::endl;
    } else {
        std::cout << "[main] No existing tables found, using defaults" << std::endl;
    }
    tableService.setTableRepo(&tableRepo);  // Enable auto-save
    std::cout << "[main] Created TableService with " << tableService.getDanhSachBan().size() << " tables" << std::endl;
    
    // Create LoginState with AuthService
    LoginState loginState(&authService);
    
    // Create FunctionState placeholder (will be recreated on transition)
    std::unique_ptr<FunctionState> functionState = nullptr;
    
    // Current state pointer
    State* currentState = &loginState;
    
    bool is_quit=false;
  
    while(!is_quit)
    {
        while(SDL_PollEvent(&event)!=0)
        {
            if(event.type==SDL_QUIT)
            {
                is_quit=true;
            }
            // Forward events to current state
            currentState->handleEvent(event);
            
            // Check for transition from LoginState to FunctionState
            if(currentState == &loginState && loginState.shouldTransition()) {
                roleStaff role = loginState.getStaffRole();
                
                // Create new FunctionState with appropriate role
                functionState = std::make_unique<FunctionState>(&menuService, &orderService, &authService, role, &userRepo, &menuRepo, &reportService, &tableService);
                currentState = functionState.get();
                
                // Reset LoginState for potential future use
                loginState.resetTransition();
                LoginState::identity_ = GUEST; // Reset identity
                
                std::cout << "[main] Transitioned to FunctionState with role: " << role << std::endl;
            }
            
            // Check for transition from FunctionState back to LoginState
            if(currentState == functionState.get() && functionState && functionState->shouldReturnToLogin()) {
                // Reset LoginState completely
                loginState.reset();
                
                // Switch back to LoginState
                currentState = &loginState;
                
                // Clear FunctionState
                functionState.reset();
                
                std::cout << "[main] Returned to LoginState from FunctionState" << std::endl;
            }
        }

        // Update current state
        currentState->update();

        SDL_SetRenderDrawColor(screen,255,255,255,255);
        SDL_RenderClear(screen);

        // Render current state
        currentState->render(screen);

        SDL_RenderPresent(screen);
    }
    
    // Save data before exit
    menuRepo.save();
    std::cout << "[main] Saved menu to data/menu.txt" << std::endl;
    orderRepo.save();
    std::cout << "[main] Saved orders to data/orders.txt" << std::endl;
    userRepo.save();
    std::cout << "[main] Saved users to data/users.txt" << std::endl;
      
    close();
}
