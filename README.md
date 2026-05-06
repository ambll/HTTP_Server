# HTTP Server

## Русский

Простой HTTP-сервер на C, написанный в учебных целях.

Сервер умеет:
- принимать TCP-подключения
- разбирать HTTP-запросы
- маршрутизировать пути к обработчикам
- отдавать HTML-страницы

### Структура проекта

```text
.
├── about.html
├── index.html
├── libs
│   ├── http.c
│   ├── http.h
│   ├── net.c
│   └── net.h
├── main.c
├── Makefile
└── page404.html
```

### Клонирование репозитория

```bash
git clone https://github.com/ambll/HTTP_Server.git
cd HTTP_Server
```

### Сборка

```bash
make
```

### Запуск

```bash
make run
```

После запуска сервер будет доступен по адресу:

```text
http://127.0.0.1:7545
```

### Очистка

```bash
make clean
```

---

## English

A simple HTTP server written in C for learning purposes.

The server can:
- accept TCP connections
- parse HTTP requests
- route paths to handlers
- serve HTML pages

### Project structure

```text
.
├── about.html
├── index.html
├── libs
│   ├── http.c
│   ├── http.h
│   ├── net.c
│   └── net.h
├── main.c
├── Makefile
└── page404.html
```

### Clone the repository

```bash
git clone https://github.com/ambll/HTTP_Server.git
cd HTTP_Server
```

### Build

```bash
make
```

### Run

```bash
make run
```

After startup, the server will be available at:

```text
http://127.0.0.1:7545
```

### Clean

```bash
make clean
```
