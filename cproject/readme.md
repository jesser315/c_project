to run the gui run  this command in the terminal:
gcc user_interface.c search.c -o user_interface.exe -I raylib-5.5_win64_mingw-w64/include -L raylib-5.5_win64_mingw-w64/lib -lraylib -lopengl32 -lgdi32 -lwinmm
.\user_interface.exe