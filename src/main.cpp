
#include "virtualmachine.h"
#include "lexer.h"
//#include <sstream>
#include <fstream>
#include "compiler.h"
#include <cstdlib>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>

// A line typed on the page: Module.readLine() of the gallery's shell, or a
// prompt() dialog without it. Null when the input ends. Free the result.
EM_ASYNC_JS(char *, webReadLine, (), {
	var line = Module.readLine ? await Module.readLine() : prompt('');
	return line === null ? 0 : stringToNewUTF8(line);
});
#endif

using namespace std;

void printValue(Value value) {
	cout << value.toString() << endl;
}

vector<Statement *> statements;

int parseFile(string fname) {
	ifstream file(fname);

	auto statement = Compiler::compile(file);
	statement->run(window);
	return 0;
}

int printAst() {
	AstUnit unit(cin);

	unit.print(cout);

	return 0;
}

int printTokens() {
	SimpleLexer lexer;

	auto tokens = lexer.tokenize(cin);

	for (auto it: tokens) {
		cout << it << endl;
	}

	return 0;
}


int main(int argc, char const *argv[])
{
	cout << "mjavascript 0.0003" << endl;

	if (argc > 1) {
		string arg1 = argv[1];
		if (arg1 == "--ast") {
			return printAst();
		}
		else if (arg1 == "--token") {
			return printTokens();
		}
		else {
			return parseFile(arg1);
		}
	}


	auto handleErrors = true;

	vector<StatementPointer> statements;

#ifdef __EMSCRIPTEN__
	while (true) {
		// The page shows the typed line itself, so there is no ">> "
		char *text = webReadLine();
		if (!text) {
			break;
		}
		string line = text;
		free(text);
#else
	while (!cin.eof()) {
		cout << ">> ";
		cout.flush();
		string line;
		getline(cin, line);
#endif
		if (handleErrors) {
			try {
				auto statement = Compiler::compile(line);
				statements.push_back(statement);
				if (statement) {
					cout << statement->run(window).toString() << endl;
				}
				else {
					cerr << "could not compile statement '" << line << "'" << endl;
				}
			}
			catch (const char *e) {
				cout << e << endl;
			}
			catch (RuntimeException &e) {
				cout << e.what << endl;
			}
			catch (CompilationException &e) {
				cout << e.token << ": " << e.what << endl;
			}
		}
		else {
			auto statement = Compiler::compile(line);
			if (statement) {
				statement->run(window);
			}
			else {
				throw RuntimeException("could not compile statement '" + line + "'");
			}
		}
	}
}
