#pragma once
// Глобальные динамические размеры симуляции частиц
inline int width = 110;         // Текущая рабочая ширина (пересчитывается в цикле)
inline int height = 46;        // Текущая рабочая высота (пересчитывается в цикле)
inline int count_all = 50;     // Стартовое количество физических объектов
inline int delay = 33;         // Задержка кадра для анимации (~30 FPS)

inline double G = 0.005;

// Загрузка кастомных настроек из входных аргументов процесса
void CustomSettings(int argc, char* argv[])
{
    if (argc >= 5)
    {
        if (atoi(argv[1]) > 110 || atoi(argv[1]) < 50) width = 50;
        else width = atoi(argv[1]);

        if (atoi(argv[2]) > 46 || atoi(argv[2]) < 20) height = 20;
        else height = atoi(argv[2]);

        if (atoi(argv[3]) > 100 || atoi(argv[3]) < 1) count_all = 50;
        else count_all = atoi(argv[3]);

        if (atoi(argv[4]) < 0) delay = 33;
        else delay = atoi(argv[4]);
    }
}

void PersonalSettings(int w, int h, int c)
{
    if (w > 110 || w < 50) width = 50;
    else width = w;

    if (h > 46 || h < 20) height = 20;
    else height = h;

    if (c > 100 || c < 1) count_all = 50;
    else count_all = c;
}