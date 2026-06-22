#include <bits/stdc++.h>
#include <windows.h>
struct TrieNode {
    std::vector<std::unique_ptr<TrieNode>> children;
    bool is_end_of_word;
    TrieNode() : children(26), is_end_of_word(false) {}
};

class TrieEngine {
private:
    std::unique_ptr<TrieNode> root;
    void fetch_words(TrieNode* node, std::string current_prefix, std::vector<std::string>& results) {
        if (!node) return;
        if (node->is_end_of_word) {
            results.push_back(current_prefix);
        }
        for (int i = 0; i < 26; ++i) {
            if (node->children[i]) {
                char next_char = 'a' + i;
                fetch_words(node->children[i].get(), current_prefix + next_char, results);
            }
        }
    }

public:
    TrieEngine() {
        root = std::make_unique<TrieNode>();
    }

    void insert(const std::string& word) {
        TrieNode* current = root.get();
        for (char ch : word) {
            int index = ch - 'a'; 
            if (!current->children[index]) {
                current->children[index] = std::make_unique<TrieNode>();
            }
            current = current->children[index].get();
        }
        current->is_end_of_word = true;
    }

    std::vector<std::string> get_suggestions(const std::string& prefix) {
        std::vector<std::string> results;
        TrieNode* current = root.get();
        for (char ch : prefix) {
            int index = ch - 'a';
            if (!current->children[index]) {
                return results; 
            }
            current = current->children[index].get();
        }
        fetch_words(current, prefix, results);
        return results;
    }
};

char getch() {
    HANDLE hStdin = GetStdHandle(STD_INPUT_HANDLE);
    DWORD mode;
    GetConsoleMode(hStdin, &mode);
    
    SetConsoleMode(hStdin, mode & ~(ENABLE_LINE_INPUT | ENABLE_ECHO_INPUT));
    
    char c = 0;
    DWORD bytesRead;
    ReadConsoleA(hStdin, &c, 1, &bytesRead, NULL);
    
    SetConsoleMode(hStdin, mode);
    return c;
}

void clear_screen() {
    system("cls"); 
}

void render_dashboard(const std::string& current_input, TrieEngine& engine) {
    clear_screen();
    std::cout << "==========================================\n";
    std::cout << "  TYPEAHEAD SEARCH CORE\n";
    std::cout << "==========================================\n\n";
    std::cout << "SEARCH QUERY: " << current_input << "_\n\n";

    if (!current_input.empty()) {
        auto start = std::chrono::high_resolution_clock::now();
        std::vector<std::string> suggestions = engine.get_suggestions(current_input);
        auto stop = std::chrono::high_resolution_clock::now();
        
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(stop - start);

        std::cout << "--- TOP SUGGESTIONS (Lookup Time: " << duration.count() << " microseconds) ---\n";
        if (suggestions.empty()) {
            std::cout << "  [No matches found]\n";
        } else {
            for (size_t i = 0; i < std::min<size_t>(5, suggestions.size()); ++i) {
                std::cout << "  * " << suggestions[i] << "\n";
            }
        }
    } else {
         std::cout << "--- TOP SUGGESTIONS ---\n";
         std::cout << "  [Start typing...]\n";
    }
    
    std::cout << "\n[Press 'ESC' to exit, 'BACKSPACE' to delete]\n";
}

int main() {
    TrieEngine engine;
    
    std::vector<std::string> dictionary = {
        "system", "systems", "sysadmin", "software", "socket",
        "engineering", "engine", "algorithm", "allocation", "pointer",
        "processor", "processing", "protocol", "program", "programmer","games","interview","coding"
    };

    for (const auto& word : dictionary) {
        engine.insert(word);
    }

    std::string current_input = "";
    render_dashboard(current_input, engine);

    while (true) {
        char c = getch(); 
        
        if (c == 27) { 
            break;
        } else if (c == 8) { 
            if (!current_input.empty()) {
                current_input.pop_back();
            }
        } else if (c >= 'a' && c <= 'z') { 
            current_input += c;
        }
        
        render_dashboard(current_input, engine);
    }

    clear_screen();
    std::cout << "Program closed.\n";
    return 0;
}
