# Micro HTTP/1.1 Server

## Project Information
- **Course:** CPAN226 Network Programming
- **Project:** Project 10
- **Student Name:** Davinder Kehal (ID# N01718686)

## Project Description
This project is a lightweight Micro HTTP/1.1 Server built in C using Winsock socket programming. The server accepts client connections from a web browser, reads HTTP GET requests, and serves static files such as HTML and CSS. It also returns a custom 404 page when a requested file does not exist.

## Features
- Socket-based server using C and Winsock
- Handles HTTP GET requests
- Serves multiple static files
- Supports:
  - `/` for the home page
  - `/about.html` for the about page
  - `/style.css` for CSS styling
- Returns a custom 404 page for invalid routes

## Technologies Used
- C
- Winsock2
- HTML
- CSS
- GCC Compiler (MinGW-w64)

## Project Structure
```text
CPAN226_Project10_Micro_HTTP_Server
│
├── server.c
├── README.md
└── www
    ├── index.html
    ├── about.html
    ├── 404.html
    └── style.css
