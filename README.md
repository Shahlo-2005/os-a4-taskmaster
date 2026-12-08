# TaskMaster — Multi-Process Task Manager

**Fan:** Operatsion tizimlar  
**Til:** C  
**Loyiha:** TaskMaster — Vazifalar boshqaruvchisi

## Loyiha haqida
TaskMaster — foydalanuvchi menyu orqali tizim vazifalarini tanlab bajaradigan C dasturi. Har bir tashqi buyruq `fork()` yordamida alohida child process ichida ishga tushiriladi, `execvp()` orqali bajariladi va parent process `waitpid()` yordamida uning tugashini kutadi.

## Asosiy imkoniyatlar
- Sana va vaqtni ko'rsatish
- Joriy ishchi papkani ko'rsatish
- Papkadagi fayllarni ro'yxatlash
- Operatsion tizim ma'lumotlarini chiqarish
- Foydalanuvchi matnini terminalga chiqarish
- Bajarilgan vazifalar tarixini, exit code va vaqtini ko'rsatish

## Ishlatilgan tizim chaqiruvlari va funksiyalar
- `fork()` — child process yaratadi.
- `execvp()` — child process ichida tashqi buyruqni ishga tushiradi.
- `waitpid()` — parent process child process tugashini kutadi.
- `WIFEXITED()` va `WEXITSTATUS()` — jarayon normal tugaganini va exit code'ni tekshiradi.
- `clock()` — bajarilish vaqtini taxminan hisoblaydi.

## Talablar
Linux, Ubuntu yoki Windows'da WSL; GCC kompilyatori.

## Kompilyatsiya va ishga tushirish
```bash
make
./taskmaster
```

Makefile'siz:
```bash
gcc -Wall -Wextra -std=c11 main.c -o taskmaster
./taskmaster
```

## Sinov
Menyudan 1–5 bandlarni bajaring, so'ng 6-band orqali tarixni ko'ring. 0 band dasturdan chiqadi.

## Cheklov
Bu o'quv loyihasi bo'lib, vazifalarni ketma-ket bajaradi. Parallel task scheduling, pipe va signal orqali bekor qilish funksiyalari kiritilmagan.
