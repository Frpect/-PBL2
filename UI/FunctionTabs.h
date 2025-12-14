#ifndef FUNCTION_TAB_H
#define FUNCTION_TAB_H

#include"Tab.h"
#include"BaseObject.h"
#include"Button.h"
#include<vector>
#include<memory>
#include<unordered_map>
#include<string>
#include<chrono>
class TextInput;
class FunctionState;
class MenuService;
class OrderService;
class AuthService;
class User;
class TableService;

struct Mon;
class DonHang;  // Forward declaration for models::DonHang

enum roleStaff
{
    Guest,      // Guest user - goes directly to MenuTab
    Cashier,    // Thu ngân (từ Waiter)
    Waitress,   // Phục vụ (mới)
    Chef,
    Maneger    
};

//Home Tab
class guestHomeTab : public Tab
{
public:
    guestHomeTab();//load cac image, bg vao truoc
    ~guestHomeTab();
    void handleEvent(SDL_Event& e) override;//Handle event cua button
    void update() override;
    void render(SDL_Renderer* des_, const SDL_Rect* clip = nullptr) override;//Render het ra - truyen tham so vi tri
    void reset(); // Reset tab state
protected:            
};
class cashierHomeTab : public Tab
{
public:
    cashierHomeTab();//load cac image, bg vao truoc
    ~cashierHomeTab();
    void handleEvent(SDL_Event& e) override;//Handle event cua button
    void update() override;
    void render(SDL_Renderer* des_, const SDL_Rect* clip = nullptr) override;//Render het ra - truyen tham so vi tri
    void reset(); // Reset tab state
protected:            
};
class waitressHomeTab : public Tab
{
public:
    waitressHomeTab();//load cac image, bg vao truoc
    ~waitressHomeTab();
    void handleEvent(SDL_Event& e) override;//Handle event cua button
    void update() override;
    void render(SDL_Renderer* des_, const SDL_Rect* clip = nullptr) override;//Render het ra - truyen tham so vi tri
    void reset(); // Reset tab state
protected:            
};

// Table Management Tab - For waitress to manage table status
class tableManagementTab : public Tab
{
public:
    tableManagementTab(TableService* tableService = nullptr);
    ~tableManagementTab();
    void handleEvent(SDL_Event& e) override;
    void update() override;
    void render(SDL_Renderer* des_, const SDL_Rect* clip = nullptr) override;
    void reset();
private:
    // Helper methods
    void updateTableDisplay();
    void renderColorfulBackground(SDL_Renderer* des_);
    
    // Data
    TableService* tableService_;
    BaseObject bG_;
    std::unique_ptr<Button> backButton_;
    
    // Table display
    std::vector<BaseObject> tableImages_;  // 30 tables (25 + takeaway + 4 more for 6x5 grid)
    std::vector<BaseObject> tableNumberTexts_;  // Table numbers
    std::vector<BaseObject> tableStatusTexts_;  // "EMPTY" or "TAKEN" text
    std::vector<bool> selectedTables_;  // Which tables are selected
    
    // Control buttons
    std::unique_ptr<Button> emptyButton_;  // "EMPTY" button
    std::unique_ptr<Button> takenButton_;  // "TAKEN" button
    
    // Legend
    BaseObject emptyLegend_;
    BaseObject takenLegend_;
};
class chefHomeTab : public Tab
{
public:
    chefHomeTab();//load cac image, bg vao truoc
    ~chefHomeTab();
    void handleEvent(SDL_Event& e) override;//Handle event cua button
    void update() override;
    void render(SDL_Renderer* des_, const SDL_Rect* clip = nullptr) override;//Render het ra - truyen tham so vi tri
    void reset(); // Reset tab state
protected:            
};
class managerHomeTab : public Tab
{
public:
    managerHomeTab();//load cac image, bg vao truoc
    ~managerHomeTab();
    void handleEvent(SDL_Event& e) override;//Handle event cua button
    void update() override;
    void render(SDL_Renderer* des_, const SDL_Rect* clip = nullptr) override;//Render het ra - truyen tham so vi tri
    void reset(); // Reset tab state
protected:            
};


//Function Tab
class menuTab : public Tab
{
public:
    menuTab(MenuService* menuService, OrderService* orderService = nullptr, AuthService* authService = nullptr);//load cac image, bg vao truoc
    ~menuTab();
    void handleEvent(SDL_Event& e) override;//Handle event cua button
    void update() override;
    void render(SDL_Renderer* des_, const SDL_Rect* clip = nullptr) override;//Render het ra - truyen tham so vi tri
    void reset(); // Reset tab state
private:
    // Helper methods
    void updateSearchResults();
    void updatePageDisplay();
    void renderMenuItem(int index, const Mon& mon, int yPos, SDL_Renderer* des_);
    int getTotalPages() const;
    void updateQuantityText(int index);
    void updateCartPopupDisplay();
    void renderCartPopup(SDL_Renderer* des_);
    void renderSuccessPopup(SDL_Renderer* des_);
    
    // Data
    MenuService* menuService_;
    OrderService* orderService_;
    AuthService* authService_;  // For getting current user's phone number
    std::unique_ptr<TextInput> searchInput_;
    std::vector<BaseObject> menuItemImages_;
    std::vector<BaseObject> menuItemNameTexts_;
    std::vector<BaseObject> menuItemPriceTexts_;
    std::vector<std::unique_ptr<Button>> plusButtons_;
    std::vector<std::unique_ptr<Button>> minusButtons_;
    std::vector<BaseObject> quantityTexts_;
    std::unique_ptr<Button> leftArrow_;
    std::unique_ptr<Button> rightArrow_;
    std::unique_ptr<Button> backButton_;
    std::unique_ptr<Button2> cartButton_;
    std::unordered_map<int, int> cart_; // menuId -> quantity
    
    // Cart popup
    bool showCartPopup_;
    BaseObject cartPopupBG_;
    std::unique_ptr<Button> closeCartButton_;
    std::unique_ptr<Button> checkoutButton_;
    std::vector<BaseObject> cartItemNameTexts_;
    std::vector<BaseObject> cartItemPriceTexts_;
    std::vector<BaseObject> cartItemQuantityTexts_;
    std::vector<std::unique_ptr<Button>> cartItemRemoveButtons_;
    BaseObject cartTotalText_;
    BaseObject cartDiscountText_;     // Discount line
    BaseObject cartFinalAmountText_;  // Final amount (Total - Discount)
    
    // Success popup
    bool showSuccessPopup_;
    BaseObject successPopupBG_;
    BaseObject qrCodeImage_;
    BaseObject successMessageText_;
    std::unique_ptr<Button> closeSuccessButton_;
    std::unique_ptr<Button> paymentSuccessButton_;
    int currentOrderId_;
    std::vector<Mon> currentResults_;
    int currentPage_;
    int itemsPerPage_;
    std::string lastSearchText_;
};

// Order Management Tab
enum class OrderFilter {
    ALL,
    CHO_THANH_TOAN,
    DA_THANH_TOAN,
    DA_HOAN_THANH,
    DA_HUY
};

class orderTab : public Tab
{
public:
    orderTab(OrderService* orderService, MenuService* menuService = nullptr, TableService* tableService = nullptr);
    ~orderTab();
    void handleEvent(SDL_Event& e) override;
    void update() override;
    void render(SDL_Renderer* des_, const SDL_Rect* clip = nullptr) override;
    void reset();
private:
    // Helper methods
    void updateSearchResults();
    void updatePageDisplay();
    void renderOrderDetailPopup(SDL_Renderer* des_);
    void renderTableSelectionPopup(SDL_Renderer* des_);
    void updateOrderDetailDisplay();
    void updateTableSelectionDisplay();
    int getTotalPages() const;
    
    // Data
    OrderService* orderService_;
    MenuService* menuService_;
    BaseObject bG_;
    std::unique_ptr<Button> backButton_;
    std::unique_ptr<TextInput> searchInput_;
    
    // Filter buttons
    std::unique_ptr<Button> filterChoThanhToan_;
    std::unique_ptr<Button> filterDaThanhToan_;
    std::unique_ptr<Button> filterDaHoanThanh_;
    std::unique_ptr<Button> filterDaHuy_;
    OrderFilter currentFilter_;
    
    // Order display
    std::vector<BaseObject> orderIdTexts_;
    std::vector<BaseObject> orderPriceTexts_;
    std::vector<BaseObject> orderStatusTexts_;
    std::vector<BaseObject> orderTimeTexts_;  // Thời gian cho đơn đã hoàn thành
    std::vector<std::unique_ptr<Button>> orderCancelButtons_;
    std::vector<std::unique_ptr<Button>> orderDetailButtons_;
    
    // Pagination
    std::unique_ptr<Button> leftArrow_;
    std::unique_ptr<Button> rightArrow_;
    int currentPage_;
    int itemsPerPage_;
    
    // Filtered orders
    std::vector<::DonHang> filteredOrders_;
    std::string lastSearchText_;
    
    // Order detail popup
    bool showOrderDetailPopup_;
    int currentSelectedOrderId_;
    std::unique_ptr<Button> closeDetailButton_;
    std::unique_ptr<Button> paymentButton_;
    std::vector<BaseObject> detailItemNameTexts_;
    std::vector<BaseObject> detailItemPriceTexts_;
    std::vector<BaseObject> detailItemQuantityTexts_;
    BaseObject detailTotalText_;
    BaseObject detailOrderIdText_;
    BaseObject detailCustomerPhoneText_;  // Customer phone number display
    
    // Table selection popup
    bool showTableSelectionPopup_;
    TableService* tableService_;
    std::vector<BaseObject> tableImages_;  // 26 tables (25 + takeaway)
    std::vector<BaseObject> tableNumberTexts_;  // Table numbers
    std::vector<bool> selectedTables_;  // Which tables are selected
    std::unique_ptr<Button> completeTableSelectionButton_;  // "Hoàn tất" button
    std::unique_ptr<Button> closeTableSelectionButton_;  // Close button
};

// Kitchen Tab - For chef to view and complete orders
class kitchenTab : public Tab
{
public:
    kitchenTab(OrderService* orderService, MenuService* menuService = nullptr);
    ~kitchenTab();
    void handleEvent(SDL_Event& e) override;
    void update() override;
    void render(SDL_Renderer* des_, const SDL_Rect* clip = nullptr) override;
    void reset();
private:
    // Helper methods
    void updateSearchResults();
    void updatePageDisplay();
    void renderOrderDetailPopup(SDL_Renderer* des_);
    void updateOrderDetailDisplay();
    int getTotalPages() const;
    
    // Data
    OrderService* orderService_;
    MenuService* menuService_;
    BaseObject bG_;
    std::unique_ptr<Button> backButton_;
    std::unique_ptr<TextInput> searchInput_;
    
    // Order display
    std::vector<BaseObject> orderIdTexts_;
    std::vector<BaseObject> orderPriceTexts_;
    std::vector<BaseObject> orderStatusTexts_;
    std::vector<std::unique_ptr<Button>> orderDetailButtons_;
    
    // Pagination
    std::unique_ptr<Button> leftArrow_;
    std::unique_ptr<Button> rightArrow_;
    int currentPage_;
    int itemsPerPage_;
    
    // Filtered orders (only orders that are paid but not completed)
    std::vector<::DonHang> filteredOrders_;
    std::string lastSearchText_;
    
    // Order detail popup
    bool showOrderDetailPopup_;
    int currentSelectedOrderId_;
    std::unique_ptr<Button> closeDetailButton_;
    std::unique_ptr<Button> completeButton_;  // "Hoàn thành" button instead of payment
    std::vector<BaseObject> detailItemNameTexts_;
    std::vector<BaseObject> detailItemPriceTexts_;
    std::vector<BaseObject> detailItemQuantityTexts_;
    BaseObject detailTotalText_;
    BaseObject detailOrderIdText_;
};

// Waitress Order Tab - For waitress to serve orders
class waitressOrderTab : public Tab
{
public:
    waitressOrderTab(OrderService* orderService, MenuService* menuService = nullptr);
    ~waitressOrderTab();
    void handleEvent(SDL_Event& e) override;
    void update() override;
    void render(SDL_Renderer* des_, const SDL_Rect* clip = nullptr) override;
    void reset();
private:
    // Helper methods
    void updateSearchResults();
    void updatePageDisplay();
    void renderOrderDetailPopup(SDL_Renderer* des_);
    void updateOrderDetailDisplay();
    int getTotalPages() const;
    void renderColorfulBackground(SDL_Renderer* des_);
    
    // Data
    OrderService* orderService_;
    MenuService* menuService_;
    BaseObject bG_;
    std::unique_ptr<Button> backButton_;
    std::unique_ptr<TextInput> searchInput_;
    
    // Order display - each order in a square box
    std::vector<BaseObject> orderIdTexts_;      // "Đơn #1"
    std::vector<BaseObject> orderTableTexts_;   // "Bàn 1" or "TakeAway"
    std::vector<BaseObject> orderStatusTexts_;  // "Chờ giao đơn" or "Đã hoàn thành"
    std::vector<BaseObject> orderTimeTexts_;    // "01/10/2025 07:00"
    std::vector<std::unique_ptr<Button>> orderDetailButtons_;  // "..." button
    std::vector<std::unique_ptr<Button>> orderDoneButtons_;    // "Done" button
    
    // Pagination
    std::unique_ptr<Button> leftArrow_;
    std::unique_ptr<Button> rightArrow_;
    int currentPage_;
    int itemsPerPage_;
    
    // Filtered orders (only orders that need serving: "Chờ giao đơn" and "Đã hoàn thành")
    std::vector<::DonHang> filteredOrders_;
    std::string lastSearchText_;
    
    // Order detail popup
    bool showOrderDetailPopup_;
    int currentSelectedOrderId_;
    std::unique_ptr<Button> closeDetailButton_;
    std::unique_ptr<Button> doneButton_;  // "Done" button in popup
    std::vector<BaseObject> detailItemNameTexts_;
    std::vector<BaseObject> detailItemPriceTexts_;
    std::vector<BaseObject> detailItemQuantityTexts_;
    BaseObject detailTotalText_;
    BaseObject detailOrderIdText_;
    BaseObject detailTableText_;
};

// Account Management Tab - For manager to create and manage user accounts
namespace Repo {
    class UserRepo;
}

class accountManagementTab : public Tab
{
public:
    accountManagementTab(AuthService* authService, Repo::UserRepo* userRepo = nullptr);
    ~accountManagementTab();
    void handleEvent(SDL_Event& e) override;
    void update() override;
    void render(SDL_Renderer* des_, const SDL_Rect* clip = nullptr) override;
    void reset();
private:
    // Helper methods
    void updateUserList();
    void updateSearchResults();
    void updatePageDisplay();
    void renderCreateAccountPopup(SDL_Renderer* des_);
    void renderViewAccountPopup(SDL_Renderer* des_);
    void clearCreateAccountInputs();
    void clearViewAccountInputs();
    int getTotalPages() const;
    
    // Data
    AuthService* authService_;
    Repo::UserRepo* userRepo_;  // For saving to file
    BaseObject bG_;
    std::unique_ptr<Button> backButton_;
    std::unique_ptr<Button> createAccountButton_;
    std::unique_ptr<TextInput> searchInput_;
    
    // User list display
    std::vector<BaseObject> usernameTexts_;
    std::vector<BaseObject> nameTexts_;
    std::vector<BaseObject> roleTexts_;
    std::vector<std::unique_ptr<Button>> viewButtons_;
    std::vector<std::unique_ptr<Button>> deleteButtons_;
    
    // Pagination
    std::unique_ptr<Button> leftArrow_;
    std::unique_ptr<Button> rightArrow_;
    int currentPage_;
    int itemsPerPage_;
    
    // All users and filtered users
    std::vector<const User*> allUsers_;
    std::vector<const User*> filteredUsers_;
    std::string lastSearchText_;
    
    // Create account popup
    bool showCreateAccountPopup_;
    std::unique_ptr<TextInput> createUsernameInput_;
    std::unique_ptr<TextInput> createPasswordInput_;
    std::unique_ptr<TextInput> createHoTenInput_;
    std::unique_ptr<TextInput> createSDTInput_;
    std::unique_ptr<TextInput> createGioiTinhInput_;
    std::unique_ptr<Button> createConfirmButton_;
    std::unique_ptr<Button> createCancelButton_;
    std::unique_ptr<Button> createRoleCashierButton_;  // Role selection buttons
    std::unique_ptr<Button> createRoleChefButton_;
    std::unique_ptr<Button> createRoleManagerButton_;
    int selectedRole_;  // 1=Cashier, 2=Waitress, 3=Chef, 4=Manager
    
    // View/Edit account popup
    bool showViewAccountPopup_;
    bool editMode_;  // false = view only, true = edit mode
    const User* currentViewingUser_;
    std::unique_ptr<TextInput> viewUsernameInput_;
    std::unique_ptr<TextInput> viewPasswordInput_;
    std::unique_ptr<TextInput> viewHoTenInput_;
    std::unique_ptr<TextInput> viewSDTInput_;
    std::unique_ptr<TextInput> viewGioiTinhInput_;
    std::unique_ptr<Button> viewEditButton_;  // "..." button to enable edit
    std::unique_ptr<Button> viewSaveButton_;
    std::unique_ptr<Button> viewCancelButton_;
    std::unique_ptr<Button> viewCloseButton_;
};

// Menu Management Tab - For manager to create and manage menu items
namespace Repo {
    class MenuRepo;
}

class menuManagementTab : public Tab
{
public:
    menuManagementTab(MenuService* menuService, Repo::MenuRepo* menuRepo = nullptr);
    ~menuManagementTab();
    void handleEvent(SDL_Event& e) override;
    void update() override;
    void render(SDL_Renderer* des_, const SDL_Rect* clip = nullptr) override;
    void reset();
private:
    // Helper methods
    void updateSearchResults();
    void updatePageDisplay();
    void renderCreateMenuPopup(SDL_Renderer* des_);
    void renderEditMenuPopup(SDL_Renderer* des_);
    void clearCreateMenuInputs();
    void clearEditMenuInputs();
    int getTotalPages() const;
    
    // Data
    MenuService* menuService_;
    Repo::MenuRepo* menuRepo_;  // For saving to file
    BaseObject bG_;
    std::unique_ptr<Button> backButton_;
    std::unique_ptr<Button> addMenuButton_;  // + button to add new menu item
    std::unique_ptr<TextInput> searchInput_;
    
    // Menu list display
    std::vector<BaseObject> menuNameTexts_;
    std::vector<BaseObject> menuPriceTexts_;
    std::vector<std::unique_ptr<Button>> editButtons_;  // ... button
    std::vector<std::unique_ptr<Button>> deleteButtons_;  // X button
    
    // Pagination
    std::unique_ptr<Button> leftArrow_;
    std::unique_ptr<Button> rightArrow_;
    int currentPage_;
    int itemsPerPage_;
    
    // All menu items and filtered items
    std::vector<Mon> allMenuItems_;
    std::vector<Mon> filteredMenuItems_;
    std::string lastSearchText_;
    
    // Create menu popup
    bool showCreateMenuPopup_;
    std::unique_ptr<TextInput> createNameInput_;
    std::unique_ptr<TextInput> createPriceInput_;
    std::unique_ptr<TextInput> createMoTaInput_;
    std::unique_ptr<Button> createConfirmButton_;
    std::unique_ptr<Button> createCancelButton_;
    
    // Edit menu popup
    bool showEditMenuPopup_;
    bool editMode_;  // false = view only, true = edit mode
    int currentEditingMenuId_;  // ID of menu item being edited
    std::unique_ptr<TextInput> editNameInput_;
    std::unique_ptr<TextInput> editPriceInput_;
    std::unique_ptr<TextInput> editMoTaInput_;
    std::unique_ptr<Button> editEditButton_;  // ... button to enable edit
    std::unique_ptr<Button> editSaveButton_;
    std::unique_ptr<Button> editCancelButton_;
    std::unique_ptr<Button> editCloseButton_;
};

// Revenue Report Tab - For manager to view revenue reports
class ReportService;

class revenueReportTab : public Tab
{
public:
    revenueReportTab(OrderService* orderService, MenuService* menuService, ReportService* reportService);
    ~revenueReportTab();
    void handleEvent(SDL_Event& e) override;
    void update() override;
    void render(SDL_Renderer* des_, const SDL_Rect* clip = nullptr) override;
    void reset();
private:
    // Helper methods
    void updateSearchResults();
    void updatePageDisplay();
    int getTotalPages() const;
    bool validateAndParseDate(int& year, int& month, int& day) const;
    std::pair<std::chrono::system_clock::time_point, std::chrono::system_clock::time_point> getTimeRange() const;
    static std::string removeVietnameseDiacritics(const std::string& str);  // Convert "gà" to "ga"
    
    // Data structures for revenue by menu item
    struct RevenueItem {
        std::string tenMon;
        int soLuong;
        double doanhThu;
    };
    
    // Data
    OrderService* orderService_;
    MenuService* menuService_;
    ReportService* reportService_;
    BaseObject bG_;
    std::unique_ptr<Button> backButton_;
    std::unique_ptr<TextInput> searchInput_;
    
    // Filter panel (right side)
    std::unique_ptr<Button> sortAscendingButton_;  // Tăng dần
    std::unique_ptr<Button> sortDescendingButton_;  // Giảm dần
    std::unique_ptr<Button> showReport_;
    std::unique_ptr<TextInput> filterYearInput_;
    std::unique_ptr<TextInput> filterMonthInput_;
    std::unique_ptr<TextInput> filterDayInput_;
    
    // Sort state
    enum class SortOrder {
        ASCENDING,
        DESCENDING
    };
    SortOrder sortOrder_;
    
    // Table display
    std::vector<BaseObject> menuNameTexts_;
    std::vector<BaseObject> quantityTexts_;
    std::vector<BaseObject> revenueTexts_;
    
    // Pagination
    std::unique_ptr<Button> leftArrow_;
    std::unique_ptr<Button> rightArrow_;
    int currentPage_;
    int itemsPerPage_;
    
    // Filtered revenue data
    std::vector<RevenueItem> allRevenueItems_;
    std::vector<RevenueItem> filteredRevenueItems_;
    std::string lastSearchText_;
    double totalRevenue_;
    
    // Total revenue display
    BaseObject totalRevenueText_;
    
    // Report popup
    bool showReportPopup_;
    BaseObject reportTemplate_;  // ReportInfo.png template
    std::unique_ptr<Button> closeReportButton_;
    TTF_Font* reportFont36_;  // Font size 36 for report text
    
    // Report data text objects (labels and values)
    BaseObject reportPeriodText_;  // Time period (first line)
    BaseObject reportTotalOrdersLabel_;
    BaseObject reportTotalOrdersValue_;
    BaseObject reportTotalRevenueLabel_;
    BaseObject reportTotalRevenueValue_;
    BaseObject reportBestSellerLabel_;
    BaseObject reportBestSellerValue_;  // Single line with all best sellers
    BaseObject reportLeastSellerLabel_;
    BaseObject reportLeastSellerValue_;  // Single line with all least sellers
    BaseObject reportGrowthLabel_;
    BaseObject reportGrowthValue_;
    
    // Helper methods for report popup
    void updateReportData();
    void renderReportPopup(SDL_Renderer* des_);
};

#endif
