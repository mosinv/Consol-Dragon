#include <iostream>
#include <windows.h>
#include <chrono>
#include <string>
#include <thread>
#include <random>

bool game = true;
int knight_choice;

std::random_device rd; 
    
std::mt19937 gen(rd()); 
// Все показатели рыцаря    
std::uniform_int_distribution<int> current_potion(0, 2); 
std::uniform_int_distribution<int> current_damage_exact(15, 25); // урон рыцаря с точечного удара
std::uniform_int_distribution<int> current_damage_strong(30, 40); // урон рыцаря с размашестого удара
std::uniform_int_distribution<int> current_damage_defense(5, 15); // урон рыцаря с защитного удара
std::uniform_int_distribution<int> current_damage_ram(25, 45); // урон рыцаря с тарана




std::uniform_int_distribution<int> current_impact_quality_damage_exact(0, 100); // От 0-5 не попал, от 5-95 обычное попадание, от 95 - 100 КРИТ => gamage_exact * 2
std::uniform_int_distribution<int> current_impact_quality_damage_strong(0, 100); // От 0-20 не попал, от 20-90 обычный удар, от 90-100 КРИТ
std::uniform_int_distribution<int> current_impact_quality_damage_defense(0, 100); // От 0-30 не попал, от 30-90 обычный удар, от 90-100 КРИТ => + 5HP
std::uniform_int_distribution<int> current_impact_quality_damage_bundle(0, 100); // 0-50 не попал => -5HP рыцарю, 50-80 попал 1 раз => - 10HP дракону, 80-95 попал 2 раза=> -30HP дракону, 95-100 попал 3 раза => - 60HP
std::uniform_int_distribution<int> current_impact_quality_damage_ram(0, 100); // От 0-70 не попал, от 70-95 обычный удар, от 95-100 КРИТ 


// Всё для рыцаря
int hp_knight = 100; // Количество здоровья у Рыцаря
int count_hill_potion = current_potion(gen); // Количество зелий исцеления: может быть от 0 до 2
int hill_potion = 20; // Сколько хилит зелье
int hill_damage_defense = 5;
int damage_blow_bundle_1 = 10; // Урон за одно касание ударом Юлой
int damage_blow_bundle_2 = 20; // Урон за второе касание ударом Юлой
int damage_blow_bundle_3 = 30; // Урон за третье касание ударом Юлой
int player_damage_bundle = 5; // Урон по рыцарю в случае не попадания ударом по дракону
int count_precision_potion = 0; // Количество зелий точности

int damage_miss_ram = 10; // урон за промах с тарана


std::uniform_int_distribution<int> current_chance_precision_potion(0, 100); // Шкала качества для выпадения с дракона зелья меткости

// Показатели дракона
std::uniform_int_distribution<int> current_impact_selection_dragon(0, 100); // выбор удара дракона

std::uniform_int_distribution<int> current_damage_dragon_claw(15, 20); // урон когтями дракона 
std::uniform_int_distribution<int> current_damage_dragon_spat_potion(15, 30); // урон выплюнувшим зельем дракона
std::uniform_int_distribution<int> current_impact_quality_damage_dragon_claw(0, 100); // 0-5 не попал, 5-95 обычное попадание дракона, 95-100 КРИТ => урон * 2
std::uniform_int_distribution<int> current_impact_quality_damage_dragon_spat_potion(0, 100); // 0-80 не попал, 80-100 попал => -10HP к следующему удару игроку
int hp_dragon = 500; // Количество здоровья у Дракона


// Все эффекты игры
bool verdigo_in_dragon = false;
int verdigo_damage = 10;
int verdigo_hit_damage = 5;
int precision_in_player = false;
int precision_effect = 20;

void slowPrint(const std::string & text, int delay_ms = 50) {
    for (char c : text) {
        std::cout << c << std::flush;
        std::this_thread::sleep_for(std::chrono::milliseconds(delay_ms));
    }
    }

int main() {
    
    SetConsoleOutputCP(65001); 
    SetConsoleCP(65001); 
    int user_menu;
    std::cout << "\033[2J\033[H";
    slowPrint("Ну что, доблестный воин, готов сразится с драконом\n", 10);
    slowPrint("Меню:\n", 10);
    slowPrint("1. Сразится с драконом\n", 10);
    slowPrint("2. Выйти из игры\n", 10);
    std::cout << "Выбери пункт меню: ";
    std::cin >> user_menu;  
    
    std::cout << std::endl;
    if (user_menu == 2) {
        return 0;

    }
    if (user_menu == 1) {
        std::cout << "\033[2J\033[H";
       
        slowPrint("Ну что, Рыцарь Кайлер, тебе нужно защитить свой город Бринстон, чтобы это сделать нужно убить Дракона\n", 10);

        std::cout << "Нажмите Enter чтобы продолжить...";
        std::cin.ignore(32767, '\n');
        std::cin.get();

        while (game) {
            // Фаза атаки рыцаря 
            std::cout << "\033[2J\033[H";
            if (count_hill_potion > 0){
            slowPrint("Количество зелий исцеления: " + std::to_string(count_hill_potion) + "\n", 5);
            }
            if (count_precision_potion > 0){
            slowPrint("Количество зелий точности: " + std::to_string(count_precision_potion) + "\n", 5);
            }
            slowPrint("Твоё здоровье: " + std::to_string(hp_knight) + "\n", 5);
            slowPrint("Количество здоровья у дракона: " + std::to_string(hp_dragon) + "\n", 5);
            slowPrint("За ход можно выбрать только одно действие\n", 5);
            slowPrint("Ты сейчас атакуешь\n", 5);
            slowPrint("1. Нанести точечный удар\n", 5);
            slowPrint("2. Нанести сильный удар\n", 5);
            slowPrint("3. Нанести защитный удар\n", 5);
            slowPrint("4. Нанести удар Юлой\n", 5);
            slowPrint("5. Нанести удар Тараном\n", 5);
            slowPrint("6. Выпить зелье здоровья\n", 5);
            slowPrint("7. Выпить зелье точности\n", 5);


            std::cout << "Выбери действие: ";
            std::cin >> knight_choice;
           

            if (knight_choice == 1) {
                int damage_exact = current_damage_exact(gen); // Урон с точечного удара + учитываем качество удара(impact_quality_damage_1)
                int hit_damage_exact = current_impact_quality_damage_exact(gen); // Качество точечного удара
                // Если качество точечного удара равна: 0-5 то не попал; 5-95 попал; 95-100 КРИТ - двойной урон 

                if (precision_effect == true){
                    if (hit_damage_exact + precision_effect < 100){
                        hit_damage_exact += precision_effect;
                    }
                    if (hit_damage_exact + precision_effect >= 100) {
                        hit_damage_exact = 100;
                    }
                    precision_effect = false;   
                    slowPrint("После зелья точности ты бьёшь точнее\n", 5);
                    std::cout << "Нажмите Enter чтобы продолжить...";
                    std::cin.ignore(32767, '\n');
                    std::cin.get();
                }
                if (hit_damage_exact >= 0 & hit_damage_exact < 5){
                    std::cout << "\033[2J\033[H";
                    slowPrint("Качество удара: " + std::to_string(hit_damage_exact) + "\n", 5);
                    slowPrint("Тебе не повезло, ты не попал по дракону\n", 5);
                    std::cout << "Нажмите Enter чтобы продолжить...";
                    std::cin.ignore(32767, '\n');
                    std::cin.get();
                }
                if (hit_damage_exact >= 5 & hit_damage_exact < 95){
                    hp_dragon = hp_dragon - damage_exact;
                    std::cout << "\033[2J\033[H";
                    slowPrint("Качество удара: " + std::to_string(hit_damage_exact) + "\n", 5);
                    slowPrint("Поздравляю, ты попал\n", 5);
                    slowPrint("Ты нанёс дракону " + std::to_string(damage_exact) + " урона\n", 5);
                    std::cout << "Нажмите Enter чтобы продолжить...";
                    std::cin.ignore(32767, '\n');
                    std::cin.get();
                }
                if (hit_damage_exact <= 95 & hit_damage_exact >= 100){
                    hp_dragon = hp_dragon - (damage_exact * 2);
                    std::cout << "\033[2J\033[H";
                    slowPrint("Качество удара: " + std::to_string(hit_damage_exact) + "\n", 5);
                    slowPrint("ААА это КРИТ, ты снёс ему " + std::to_string(damage_exact * 2) + " урона\n", 5);
                    std::cout << "Нажмите Enter чтобы продолжить...";
                    std::cin.ignore(32767, '\n');
                    std::cin.get();
                }
            }

            if (knight_choice == 2) {
                int damage_strong = current_damage_strong(gen);  // Урон от сильного удара + учитываем качество удара(impact_quality_damage_2)
                int hit_damage_strong = current_impact_quality_damage_strong(gen); // Качество сильного удара
                // Если качество сильного удара равно: 0-20 не попал, 20-90 обычный удар, 90-100 КРИТ - двойной урон
                if (precision_effect == true){
                    if (hit_damage_strong + precision_effect < 100){
                        hit_damage_strong += precision_effect;
                    }
                    if (hit_damage_strong + precision_effect >= 100) {
                        hit_damage_strong = 100;
                    }   
                
                    precision_effect = false;
                    slowPrint("После зелья точности ты бьёшь точнее\n", 5);
                    std::cout << "Нажмите Enter чтобы продолжить...";
                    std::cin.ignore(32767, '\n');
                    std::cin.get();
                }
                if (hit_damage_strong >= 0 & hit_damage_strong < 20){
                    std::cout << "\033[2J\033[H";
                    slowPrint("Качество удара: " + std::to_string(hit_damage_strong) + "\n", 5);
                    slowPrint("Эх, не попал\n", 5);
                    std::cout << "Нажмите Enter чтобы продолжить...";
                    std::cin.ignore(32767, '\n');
                    std::cin.get();
                }

                if (hit_damage_strong >= 20 & hit_damage_strong < 90){
                    hp_dragon = hp_dragon - damage_strong;
                    std::cout << "\033[2J\033[H";
                    slowPrint("Качество удара: " + std::to_string(hit_damage_strong) + "\n", 5);
                    slowPrint("Молодец, ты снёс ему " + std::to_string(damage_strong) + " урона\n", 5);
                    std::cout << "Нажмите Enter чтобы продолжить...";
                    std::cin.ignore(32767, '\n');
                    std::cin.get();
                }
            

                if (hit_damage_strong >= 90 & hit_damage_strong < 100){
                    hp_dragon = hp_dragon - (damage_strong * 2);
                    std::cout << "\033[2J\033[H";
                    slowPrint("Качество удара: " + std::to_string(hit_damage_strong) + "\n", 5);
                    slowPrint("Ничё ты даёшь, это КРИТ\n", 5);
                    slowPrint("Ты нанёс ему " + std::to_string(damage_strong * 2) + " урона\n", 5);
                    std::cout << "Нажмите Enter чтобы продолжить...";
                    std::cin.ignore(32767, '\n');
                    std::cin.get();
                }

            }

            if (knight_choice == 3){
                int damage_defense = current_damage_defense(gen);  // Урон от сильного удара + учитываем качество удара(impact_quality_damage_2)
                int hit_damage_defense = current_impact_quality_damage_defense(gen); // Качество сильного удара

                if (precision_effect == true){
                    if (hit_damage_defense + precision_effect < 100){
                        hit_damage_defense += precision_effect;
                    }
                    if (hit_damage_defense + precision_effect >= 100) {
                        hit_damage_defense = 100;
                    }
                    precision_effect = false;   
                    slowPrint("После зелья точности ты бьёшь точнее\n", 5);
                    std::cout << "Нажмите Enter чтобы продолжить...";
                    std::cin.ignore(32767, '\n');
                    std::cin.get();
                }
                if (hit_damage_defense >= 0 & hit_damage_defense < 30){
                    std::cout << "\033[2J\033[H";
                    slowPrint("Качество удара: " + std::to_string(hit_damage_defense) + "\n", 5);
                    slowPrint("Ты пытался сделать лёгкий удар но не попал\n", 5);
                    std::cout << "Нажмите Enter чтобы продолжить...";
                    std::cin.ignore(32767, '\n');
                    std::cin.get();
                }

                if (hit_damage_defense >= 30 & hit_damage_defense < 90){
                    hp_dragon = hp_dragon - damage_defense;
                    
                    std::cout << "\033[2J\033[H";
                    slowPrint("Качество удара: " + std::to_string(hit_damage_defense) + "\n", 5);
                    slowPrint("Молодец, попал\n", 5);
                    slowPrint("Ты нанёс " + std::to_string(damage_defense) + " урона\n", 5);
                    std::cout << "Нажмите Enter чтобы продолжить...";
                    std::cin.ignore(32767, '\n');
                    std::cin.get();
                }
                if (hit_damage_defense >= 90 & hit_damage_defense <= 100){
                    hp_dragon = hp_dragon - damage_defense;
                    if (hp_knight + hill_damage_defense >= 100){
                        hp_knight = 100;
                    }
                    if (hp_knight + hill_damage_defense < 100){
                        hp_knight = hp_knight + hill_damage_defense;
                    }
                    std::cout << "\033[2J\033[H";
                    slowPrint("Качество удара: " + std::to_string(hit_damage_defense) + "\n", 5);
                    slowPrint("Ты так изящно нанёс удар, что смог востановиться +5HP\n", 5);
                    slowPrint("Ты нанёс " + std::to_string(damage_defense) + " урона\n", 5);
                    slowPrint("Теперь у тебя " + std::to_string(hp_knight) + " здоровья\n", 5);
                    std::cout << "Нажмите Enter чтобы продолжить...";
                    std::cin.ignore(32767, '\n');
                    std::cin.get();
                }
            }
        
            if (knight_choice == 4) {
                int hit_damage_bundle = current_impact_quality_damage_bundle(gen);
                if (precision_effect == true){
                    if (hit_damage_bundle + precision_effect < 100){
                        hit_damage_bundle += precision_effect;
                    }
                    if (hit_damage_bundle + precision_effect >= 100) {
                        hit_damage_bundle = 100;
                    }   
                    precision_effect = false;
                    slowPrint("После зелья точности ты бьёшь точнее\n", 5);
                    std::cout << "Нажмите Enter чтобы продолжить...";
                    std::cin.ignore(32767, '\n');
                    std::cin.get();
                }
                if (hit_damage_bundle >= 0 & hit_damage_bundle < 50) {
                    hp_knight = hp_knight - player_damage_bundle;
                    std::cout << "\033[2J\033[H";
                    slowPrint("Качество удара: " + std::to_string(hit_damage_bundle) + "\n", 5);
                    slowPrint("Сожалею, ты не попал по дракон, а он тебя остановил, и он нанёс тебе " + std::to_string(player_damage_bundle) + " урона\n", 2);
                    std::cout << "Нажмите Enter чтобы продолжить...";
                    std::cin.ignore(32767, '\n');
                    std::cin.get();
                }
                if (hit_damage_bundle >= 50 & hit_damage_bundle < 80){
                    hp_dragon = hp_dragon - damage_blow_bundle_1;
                    std::cout << "\033[2J\033[H";
                    slowPrint("Качество удара: " + std::to_string(hit_damage_bundle) + "\n", 5);
                    slowPrint("Поздравляю ты смог раскрутится 1 раз\n", 5);
                    slowPrint("Ты нанёс " +  std::to_string(damage_blow_bundle_1) + " урона\n", 5);
                    std::cout << "Нажмите Enter чтобы продолжить...";
                    std::cin.ignore(32767, '\n');
                    std::cin.get();

                    
                }
                if (hit_damage_bundle >= 80 & hit_damage_bundle < 95){
                    hp_dragon = hp_dragon - (damage_blow_bundle_1 + damage_blow_bundle_2);
                    std::cout << "\033[2J\033[H";
                    slowPrint("Качество удара: " + std::to_string(hit_damage_bundle) + "\n", 5);
                    slowPrint("ВАУ, ты смог раскрутится 2 раза\n");
                    slowPrint("Ты нанёс " +  std::to_string(damage_blow_bundle_1 + damage_blow_bundle_2) + " урона\n", 5);
                    std::cout << "Нажмите Enter чтобы продолжить...";
                    std::cin.ignore(32767, '\n');
                    std::cin.get();
                }
                if (hit_damage_bundle >= 95 & hit_damage_bundle <= 100){
                    verdigo_in_dragon = true; // Эффект головокружения
                    std::cout << "\033[2J\033[H";
                    slowPrint("Качество удара: " + std::to_string(hit_damage_bundle) + "\n", 5);
                    hp_dragon = hp_dragon - (damage_blow_bundle_1 + damage_blow_bundle_2 + damage_blow_bundle_3);
                    slowPrint("ЧТО ЗА ИДЕАЛЬНАЯ РАСКРУТКА, ты попал все 3 раза\n", 5);
                    slowPrint("Ты нанёс " + std::to_string(damage_blow_bundle_1 + damage_blow_bundle_2 + damage_blow_bundle_3) + " урона\n", 5);
                    std::cout << "Нажмите Enter чтобы продолжить...";
                    std::cin.ignore(32767, '\n');
                    std::cin.get();
                    

                }
            }
            if (knight_choice == 5){
                int damage_ram = current_damage_ram(gen);
                int hit_damage_ram = current_impact_quality_damage_ram(gen);
                if (hit_damage_ram >= 0 & hit_damage_ram < 70){
                    hp_knight -= damage_miss_ram;
                    std::cout << "\033[2J\033[H";
                    slowPrint("Качество удара: " + std::to_string(hit_damage_ram) + "\n", 5);
                    slowPrint("Ты решил разбежаться, чтобы ударить дракона,но увы\n", 5);
                    slowPrint("Ты нанёс себе " + std::to_string(damage_miss_ram) + " урона\n", 5);
                    std::cout << "Нажмите Enter чтобы продолжить...";
                    std::cin.ignore(32767, '\n');
                    std::cin.get(); 
                    
                }
                if (hit_damage_ram >= 70 & hit_damage_ram < 95){
                    hp_dragon -= damage_ram;
                    std::cout << "\033[2J\033[H";
                    slowPrint("Качество удара: " + std::to_string(hit_damage_ram) + "\n", 5);
                    slowPrint("Ты попал в бок дракона и нанёс " + std::to_string(damage_ram) + " урона\n", 5);
                    std::cout << "Нажмите Enter чтобы продолжить...";
                    std::cin.ignore(32767, '\n');
                    std::cin.get(); 
                    
                }
                if (hit_damage_ram >= 95 & hit_damage_ram <= 100){
                    hp_dragon -= (damage_ram * 2);
                    std::cout << "\033[2J\033[H";
                    slowPrint("Качество удара: " + std::to_string(hit_damage_ram) + "\n", 5);
                    slowPrint("ТЫ СНЁС ДРАКОНА С НОГ\n", 5);
                    slowPrint("Ты нанёс " + std::to_string(damage_ram * 2) + " урона\n", 5);
                    slowPrint("Дракон пропускает следующий ход\n", 5);
                    std::cout << "Нажмите Enter чтобы продолжить...";
                    std::cin.ignore(32767, '\n');
                    std::cin.get();
                    continue;
                }
            }

            if (knight_choice == 6){
                if (count_hill_potion > 0){
                    count_hill_potion = count_hill_potion - 1;
                   if (hp_knight + hill_potion > 100){
                    hp_knight = 100;
                }
                    if (hp_knight + hill_potion <= 100){
                    hp_knight = hp_knight + hill_potion;
                }
                std::cout << "\033[2J\033[H";
                slowPrint("Ты решил исцелится\n", 5);
                slowPrint("Теперь твое здоровье равно " + std::to_string(hp_knight) + " \n", 5);
                std::cout << "Нажмите Enter чтобы продолжить...";
                std::cin.ignore(32767, '\n');
                std::cin.get(); 
                continue;
                }
                if (count_hill_potion == 0){
                    std::cout << "\033[2J\033[H";
                    slowPrint("Сожалею, но у тебя нет зелий исцеления\n", 5);
                    std::cout << "Нажмите Enter чтобы продолжить...";
                    std::cin.ignore(32767, '\n');
                    std::cin.get();
                    continue; 
                }
            }

            if (knight_choice == 7){
                if (count_precision_potion > 0){
                    precision_in_player = true;
                    std::cout << "\033[2J\033[H";
                    slowPrint("Теперь ты бьёшь точнее на" + std::to_string(precision_effect) + " единиц\n", 5);
                    std::cout << "Нажмите Enter чтобы продолжить...";
                    std::cin.ignore(32767, '\n');
                    std::cin.get();
                    continue;  
                }
                if (count_precision_potion == 0){
                    std::cout << "\033[2J\033[H";
                    slowPrint("Сожалею, что ты пьёшь из пустой бутылки\n", 5);
                    std::cout << "Нажмите Enter чтобы продолжить...";
                    std::cin.ignore(32767, '\n');
                    std::cin.get();
                    continue;
                }
            }

            // Фаза атаки дракона
            std::cout << "\033[2J\033[H";
            slowPrint("Сейчас атакует дракон, берегись\n", 5);
            std::cout << "Нажмите Enter чтобы продолжить...";
            std::cin.ignore(32767, '\n');
            std::cin.get();
            int impact_selection_dragon = current_impact_selection_dragon(gen);
            
        
            if (verdigo_in_dragon == true){

                std::cout << "\033[2J\033[H";
                slowPrint("Напомню, на дракона наложен эффект \"Головокружение\"\n", 5);
                std::cout << "Нажмите Enter чтобы продолжить...";
                std::cin.ignore(32767, '\n');
                std::cin.get();
            }
            

            if (impact_selection_dragon >= 0 & impact_selection_dragon <= 70){
                int damage_dragon_claw = current_damage_dragon_claw(gen);
                int hit_damage_dragon_claw = current_impact_quality_damage_dragon_claw(gen);
                if (verdigo_in_dragon == true){
                if (hit_damage_dragon_claw - verdigo_hit_damage > 0){
                    hit_damage_dragon_claw = hit_damage_dragon_claw - verdigo_hit_damage;
                }
                if (hit_damage_dragon_claw - verdigo_damage == 0){
                    hit_damage_dragon_claw = 0;
                }

                if (damage_dragon_claw - verdigo_damage > 0){
                    damage_dragon_claw = damage_dragon_claw - verdigo_damage;
                }
                if (damage_dragon_claw - verdigo_damage == 0){
                    damage_dragon_claw = 0;
                }
                verdigo_in_dragon = false;
            }
                if (hit_damage_dragon_claw >= 0 & hit_damage_dragon_claw < 5){
                std::cout << "\033[2J\033[H";
                slowPrint("Качество удара дракона: " + std::to_string(hit_damage_dragon_claw) + "\n", 5);
                slowPrint("Молодец, ты увернулся\n", 5);
                std::cout << "Нажмите Enter чтобы продолжить...";
                std::cin.ignore(32767, '\n');
                std::cin.get();
            }
                if (hit_damage_dragon_claw >= 5 & hit_damage_dragon_claw < 95){
                hp_knight = hp_knight - damage_dragon_claw;
                std::cout << "\033[2J\033[H";
                slowPrint("Качество удара дракона: " + std::to_string(hit_damage_dragon_claw) + "\n", 5);
                slowPrint("А дракон попал и нанёс " + std::to_string(damage_dragon_claw) + " урона\n", 5);
                std::cout << "Нажмите Enter чтобы продолжить...";
                std::cin.ignore(32767, '\n');
                std::cin.get();
            }
                if (hit_damage_dragon_claw >= 95 & hit_damage_dragon_claw <= 100){
                hp_knight = hp_knight - (damage_dragon_claw * 2);
                std::cout << "\033[2J\033[H";
                slowPrint("Качество удара дракона: " + std::to_string(hit_damage_dragon_claw) + "\n" , 5);
                slowPrint("А дракон КРИТАНУЛ и нанёс " + std::to_string(damage_dragon_claw * 2) + " урона\n", 5);
                std::cout << "Нажмите Enter чтобы продолжить...";
                std::cin.ignore(32767, '\n');
                std::cin.get();

            }
        }
        if (impact_selection_dragon > 70 & impact_selection_dragon <= 100){
            int damage_dragon_spat_potion = current_damage_dragon_spat_potion(gen);
            int hit_damage_dragon_spat_potion = current_impact_quality_damage_dragon_spat_potion(gen);
            if (verdigo_in_dragon == true){
                if (hit_damage_dragon_spat_potion - verdigo_hit_damage > 0){
                    hit_damage_dragon_spat_potion -= verdigo_hit_damage;
                }
                if (hit_damage_dragon_spat_potion - verdigo_hit_damage == 0){
                    hit_damage_dragon_spat_potion = 0;
                }
                if (damage_dragon_spat_potion - verdigo_damage > 0){
                    damage_dragon_spat_potion -= verdigo_damage;
                }
                if (damage_dragon_spat_potion - verdigo_damage == 0){
                    damage_dragon_spat_potion = 0;
                }
                verdigo_in_dragon = false;
            }
            int chance_precision_potion = current_chance_precision_potion(gen);
            if (hit_damage_dragon_spat_potion >= 0 & hit_damage_dragon_spat_potion < 80){
                std::cout << "\033[2J\033[H";
                slowPrint("Качество удара дракона: " + std::to_string(hit_damage_dragon_spat_potion) + "\n", 5);
                slowPrint("Дракон плюнул в тебя зельем, но тщетно\n", 5);
                std::cout << "Нажмите Enter чтобы продолжить...";
                std::cin.ignore(32767, '\n');
                std::cin.get();
            }
            if (impact_selection_dragon >= 80 & impact_selection_dragon <= 100){
                if (chance_precision_potion >= 0 & chance_precision_potion < 95){
                    hp_knight -= damage_dragon_spat_potion;
                    std::cout << "\033[2J\033[H";
                    slowPrint("Качество удара дракона: " + std::to_string(hit_damage_dragon_spat_potion) + "\n", 5);
                    slowPrint("Дракон плюётся зельем и наносит тебе " + std::to_string(damage_dragon_spat_potion) + " урона\n", 5);
                    std::cout << "Нажмите Enter чтобы продолжить...";
                    std::cin.ignore(32767, '\n');
                    std::cin.get();
                }
                if (chance_precision_potion >= 95 & chance_precision_potion <= 100){
                    chance_precision_potion += 1;
                    std::cout << "\033[2J\033[H";
                    slowPrint("Качество удара дракона: " + std::to_string(hit_damage_dragon_spat_potion) + "\n", 5);
                    slowPrint("Дракон плюётся зельем и наносит " + std::to_string(damage_dragon_spat_potion) + " урона\?7n", 5);
                    slowPrint("Но погоди, в слизи что-то есть. ЭТО ЗЕЛЬЕ ТОЧНОСТИ\n");
                    std::cout << "Нажмите Enter чтобы продолжить...";
                    std::cin.ignore(32767, '\n');
                    std::cin.get();
                }
            }
        }
    }
}
return 0;
}
            
        




            
            
 
