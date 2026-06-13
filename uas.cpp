#include <iostream>
#include <stack>
#include <string>

using namespace std;

class TextEditor {
private:
    string text;
    stack<string> undoStack;
    stack<string> redoStack;

public:
    void addText(string newText) {
        undoStack.push(text); // Simpan kondisi sebelumnya
        text += newText;

        // Kosongkan redo karena ada perubahan baru
        while (!redoStack.empty()) {
            redoStack.pop();
        }

        cout << "Teks berhasil ditambahkan.\n";
    }

    void undo() {
        if (undoStack.empty()) {
            cout << "Tidak ada aksi untuk di-undo.\n";
            return;
        }

        redoStack.push(text);
        text = undoStack.top();
        undoStack.pop();

        cout << "Undo berhasil.\n";
    }

    void redo() {
        if (redoStack.empty()) {
            cout << "Tidak ada aksi untuk di-redo.\n";
            return;
        }

        undoStack.push(text);
        text = redoStack.top();
        redoStack.pop();

        cout << "Redo berhasil.\n";
    }

    void display() {
        cout << "\nIsi Teks Saat Ini:\n";
        cout << "\"" << text << "\"" << endl;
    }
};

int main() {
    TextEditor editor;
    int pilihan;
    string input;

    do {
        cout << "\n===== MENU EDITOR TEKS =====\n";
        cout << "1. Tambah Teks\n";
        cout << "2. Undo\n";
        cout << "3. Redo\n";
        cout << "4. Tampilkan Teks\n";
        cout << "0. Keluar\n";
        cout << "Pilihan: ";
        cin >> pilihan;
        cin.ignore();

        switch (pilihan) {
            case 1:
                cout << "Masukkan teks: ";
                getline(cin, input);
                editor.addText(input);
                break;

            case 2:
                editor.undo();
                break;

            case 3:
                editor.redo();
                break;

            case 4:
                editor.display();
                break;

            case 0:
                cout << "Program selesai.\n";
                break;

            default:
                cout << "Pilihan tidak valid.\n";
        }

    } while (pilihan != 0);

    return 0;
}

