#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <new>

#define ARRAY_SIZE(a) (sizeof(a) / sizeof((a)[0]))

template <typename typeArray> struct m_vector {
	typeArray *arr;
	uint16_t elementNum;
};
template <typename typeArray> void vPushback(m_vector<typeArray> *const vec, typeArray val) {
	vec->elementNum++;
	if (vec->elementNum > 1) {
		vec->arr = static_cast<decltype(vec->arr)>(realloc(vec->arr, vec->elementNum * sizeof(typeArray)));
	}
	else {
		vec->arr = static_cast<decltype(vec->arr)>(malloc(vec->elementNum * sizeof(typeArray)));
	}
	vec->arr[vec->elementNum - 1] = val;
}
template <typename typeArray> void vErase(m_vector<typeArray> *const vec) {
	vec->elementNum--;
	vec->arr = static_cast<decltype(vec->arr)>(realloc(vec->arr, vec->elementNum * sizeof(typeArray)));
}
template <typename typeArray> void vFree(m_vector<typeArray> *const vec) {
	free(vec->arr);
}

char *fgets_until(char *buf, size_t size, int delim, FILE *file) {
	size_t i = 0;
	char letter = static_cast<decltype(letter)>(fgetc(file));
	while ((i + 1) < size && EOF != letter) {
		if (letter == delim) break;
		buf[i++] = letter;
		letter = static_cast<decltype(letter)>(fgetc(file));
	}
	buf[i] = '\0';

	if (0 == i && EOF == letter) return nullptr;
	return buf;
}

enum m_argProgIndex: uint8_t {
	pathBuild = 0,
};
constexpr const char *m_argProg[] = {
	"--path-build"
};

enum m_buildInfoIndex: uint8_t {
	name = 0,
	version,
	programType,
	buildType,
	mainFilePath,
	lastElement,
};
constexpr const char *m_buildInfoStr[m_buildInfoIndex::lastElement] = {
	"name",
	"version",
	"programType",
	"buildType",
	"mainFilePath",
};
using m_buildInfo = char *[m_buildInfoIndex::lastElement];
// constexpr const char *m_buildInfo[m_buildInfoIndex::lastElement] = {};

const char *trailing_word(const char *str) {
	size_t last = strlen(str);
	for (; last--;) {
		if (!isalnum(str[last])) {
			return str + last + 1;
		}
	}
	return nullptr;
}

#define VAR_TO_STR(var) trailing_word(#var)

int main(int argc, const char **argv) {
	char *argVal[ARRAY_SIZE(m_argProg)] = {};
	memset(argVal, 0, sizeof(argVal));

	#pragma region argument
	/* if (1 >= argc) {
		printf("you must use argument! : %d", argc);
		exit(1);
	}
	else  */ if (1 < argc) {
		for (uint8_t i = ARRAY_SIZE(m_argProg); i--;) {
			for (decltype(argc) j = argc; 1 < j--;) {
				if (0 == strncmp(argv[j], m_argProg[i], strlen(m_argProg[i]))) {
					argVal[i] = new (std::nothrow) char[strlen(argv[j] + strlen(m_argProg[i]) + 2) + 2];
					if (nullptr == argVal[i]) {
						printf("error in \'new\' keyword!");
						exit(1);
					}
					strcpy_s(argVal[i], strlen(argv[j] + strlen(m_argProg[i]) + 2) + 2, argv[j] + strlen(m_argProg[i]) + 1);
				}
			}
			/* if (nullptr == argVal[i]) {
				printf("you must add \'%s\'", m_argProg[i]);
				exit(1);
			} */
			printf("you add in \'%s\' this : \'%s\'\n", m_argProg[i], argVal[i]);
		}
	}

	if (nullptr == argVal[m_argProgIndex::pathBuild]) {
		const char defaultBuildPath[] = "./build.mrb";
		argVal[m_argProgIndex::pathBuild] = new (std::nothrow) char[strlen(defaultBuildPath) + 1];
		strcpy_s(argVal[m_argProgIndex::pathBuild], strlen(defaultBuildPath) + 1, defaultBuildPath);
	}


	#pragma endregion

	#pragma region build info
	m_buildInfo buildInfo = {};
	memset(&buildInfo, 0, sizeof(buildInfo));
	{
		FILE *fileBuild = nullptr;
		fopen_s(&fileBuild, argVal[pathBuild], "r");
		char letter = 0;
		int firstPos = 0, lastPos = 0;
		while (0 == feof(fileBuild)) {
			letter = static_cast<decltype(letter)>(fgetc(fileBuild));
			for (uint8_t i = m_buildInfoIndex::lastElement; i--;) {
				while (0 != isspace(letter)) {
					letter = static_cast<decltype(letter)>(fgetc(fileBuild));
				}
				if (m_buildInfoStr[i][0] != letter) { continue; }

				for (uint8_t j = 0; strlen(m_buildInfoStr[i]) > j; j++) {
					if ('\0' == m_buildInfoStr[i][j]) { break; }
					if (letter != m_buildInfoStr[i][j]) { goto endLoopWord; }
					printf("%c", letter);
					letter = static_cast<decltype(letter)>(fgetc(fileBuild));
				}

				while (0 != isspace(letter)) {
					letter = static_cast<decltype(letter)>(fgetc(fileBuild));
				}
				if ('=' != letter) { puts("error in file write! \' \'"); exit(1); }
				printf("%c", letter);
				letter = static_cast<decltype(letter)>(fgetc(fileBuild));

				while (0 != isspace(letter)) {
					letter = static_cast<decltype(letter)>(fgetc(fileBuild));
				}
				if ('\"' != letter) { puts("error in file write! \'\"\'"); exit(1); }
				printf("%c", letter);
				letter = static_cast<decltype(letter)>(fgetc(fileBuild));

				firstPos = ftell(fileBuild), lastPos = 0;
				while (';' != letter) {
					letter = static_cast<decltype(letter)>(fgetc(fileBuild));
				}
				fseek(fileBuild, -2, SEEK_CUR);
				lastPos = ftell(fileBuild);
				letter = static_cast<decltype(letter)>(fgetc(fileBuild));
				if ('\"' != letter) { puts("error in file write! \'\"\'"); exit(1); }
				letter = static_cast<decltype(letter)>(fgetc(fileBuild));
				if (';' != letter) { puts("error in file write! \';\'"); exit(1); }
				printf("%c", letter);
				fseek(fileBuild, firstPos - 1, SEEK_SET);
				printf("%d\n", lastPos - firstPos + 1);

				buildInfo[i] = new (std::nothrow) char[static_cast<size_t>(lastPos - firstPos + 1 + 1)];
				for (int j = 0; (lastPos - firstPos + 1) > j; j++) {
					letter = static_cast<decltype(letter)>(fgetc(fileBuild));
					if ('\\' == letter) { letter = static_cast<decltype(letter)>(fgetc(fileBuild)); }
					buildInfo[i][j] = letter;
					printf("%c", letter);
				}
				buildInfo[i][(lastPos - firstPos + 1)] = '\0';
				puts("\n");
				puts(buildInfo[i]);
				endLoopWord:;
			}
		}
		fclose(fileBuild);
	}

	for (uint8_t i = sizeof(buildInfo) / sizeof(buildInfo[0]); i--;) {
		if (nullptr == buildInfo[i]) {
			puts("error not found");
		}
	}

	#pragma endregion

	#pragma region compile

	FILE *fileCode = nullptr, *fileComp = nullptr;
	{
		struct m_checker {
			enum typeIndex: uint8_t {
				unknownType = 0,
				variable,
				function,
			} type;
			enum accessModeIndex: uint8_t {
				unknownAccess = 0,
				read,
				write,
			} accessMode;
			char *name;
			char *param;
			size_t returnedSize;
		};

		m_vector<m_checker> checker = {};
		memset(&checker, 0, sizeof(checker));

		fopen_s(&fileCode, buildInfo[m_buildInfoIndex::mainFilePath], "r");
		fopen_s(&fileComp, "comp.cpp", "w");
		char letter = static_cast<decltype(letter)>(fgetc(fileCode));

		fprintf(fileComp, "#include<cstdio>\n#define print printf\n");
		printf("\ncode(%s):\n", buildInfo[m_buildInfoIndex::mainFilePath]);
		putchar(letter);
		while (0 == feof(fileCode)) {
			while (0 != isspace(letter)) {
				letter = static_cast<decltype(letter)>(fgetc(fileCode));
			}
			printf("%c", letter);
			switch (letter) {
				case 'f':
					{
						putchar(letter);
						{
							char str[] = "fn";
							for (uint8_t i = 1; strlen(str) > i; i++) {
								letter = static_cast<decltype(letter)>(fgetc(fileCode));
								if (letter != str[i]) { break; }
								if (letter != str[i]) { str[0] = 0; break; }
							}
							if (0 != str[0]) vPushback(&checker, { m_checker::typeIndex::function, m_checker::accessModeIndex::write, new char[16], new char[64], 0 });
							printf("fn ");
						}
						while (0 != isspace(letter)) {
							letter = static_cast<decltype(letter)>(fgetc(fileCode));
						}
						fscanf_s(fileCode, " %15[a-zA-Z]", checker.arr[checker.elementNum - 1].name, static_cast<unsigned>(16));
						letter = static_cast<decltype(letter)>(fgetc(fileCode));
						printf("%s", checker.arr[checker.elementNum - 1].name);
						while (0 != isspace(letter)) {
							letter = static_cast<decltype(letter)>(fgetc(fileCode));
						}
						{
							if ('(' != letter) { puts("not found '('"); exit(1); }
							letter = static_cast<decltype(letter)>(fgetc(fileCode));

							char str[] = "void";
							for (size_t i = 0; i < strlen(str); i++) {
								if (letter != str[i]) { str[0] = 0; break; }
								letter = static_cast<decltype(letter)>(fgetc(fileCode));
							}
							if (0 == str[0]) { puts("only void params"); exit(1); }
							printf("(void)");
						}
						letter = static_cast<decltype(letter)>(fgetc(fileCode));
						while (0 != isspace(letter)) {
							letter = static_cast<decltype(letter)>(fgetc(fileCode));
						}
						if (':' != letter) { puts("error: expected ':'"); exit(1); }
						printf(":");
						letter = static_cast<decltype(letter)>(fgetc(fileCode));
						while (0 != isspace(letter)) {
							letter = static_cast<decltype(letter)>(fgetc(fileCode));
						}
						if ('i' != letter) { puts("error: expected i8/i16/i32"); exit(1); }
						if (1 != fscanf_s(fileCode, "%zu", &checker.arr[checker.elementNum - 1].returnedSize)) {
							puts("error: bad return type"); exit(1);
						}
						letter = static_cast<decltype(letter)>(fgetc(fileCode));
						fprintf(fileComp, "%s %s%s", (32 == checker.arr[checker.elementNum - 1].returnedSize) ? "int" : "short", checker.arr[checker.elementNum - 1].name, "() {");
						letter = static_cast<decltype(letter)>(fgetc(fileCode));
						while (0 != isspace(letter)) {
							letter = static_cast<decltype(letter)>(fgetc(fileCode));
						}
						if ('{' != letter) { puts("expected '{'"); exit(1); }
					}
					break;
				case '}':
					fputc(letter, fileComp);
					if (0 == checker.elementNum) { puts("unexpected '}'"); exit(1); }
					if (nullptr != checker.arr[checker.elementNum - 1].name) {
						delete[] checker.arr[checker.elementNum - 1].name;
						checker.arr[checker.elementNum - 1].name = nullptr;
					}
					if (nullptr != checker.arr[checker.elementNum - 1].param) {
						delete[] checker.arr[checker.elementNum - 1].param;
						checker.arr[checker.elementNum - 1].param = nullptr;
					}
					vErase(&checker);
					break;
				default:
					ungetc(letter, fileCode);
					vPushback(&checker, { m_checker::typeIndex::unknownType, m_checker::accessModeIndex::read, new char[16], new char[64], 0 });
					fscanf_s(fileCode, "%15[a-zA-Z]", checker.arr[checker.elementNum - 1].name, (unsigned)16);
					if (0 == strcmp(checker.arr[checker.elementNum - 1].name, "return")) {
						fprintf(fileComp, "return ");
						letter = static_cast<decltype(letter)>(fgetc(fileCode));
						while (0 != isspace(letter)) {
							letter = static_cast<decltype(letter)>(fgetc(fileCode));
						}
						while (';' != letter && EOF != letter) {
							fputc(letter, fileComp);
							letter = static_cast<decltype(letter)>(fgetc(fileCode));
						}
						fputc(';', fileComp);
						delete[] checker.arr[checker.elementNum - 1].name;
						checker.arr[checker.elementNum - 1].name = nullptr;
						delete[] checker.arr[checker.elementNum - 1].param;
						checker.arr[checker.elementNum - 1].param = nullptr;
						vErase(&checker);
						break;
					}
					letter = static_cast<decltype(letter)>(fgetc(fileCode));
					while (0 != isspace(letter)) {
						letter = static_cast<decltype(letter)>(fgetc(fileCode));
					}
					if ('(' == letter) {
						checker.arr[checker.elementNum - 1].type = m_checker::typeIndex::function;
						fscanf_s(fileCode, "%63[^)]", checker.arr[checker.elementNum - 1].param, (unsigned)64);
					}
					else {
						checker.arr[checker.elementNum - 1].type = m_checker::typeIndex::variable;
					}
					letter = static_cast<decltype(letter)>(fgetc(fileCode));
					while (';' != letter && '\n' != letter) {
						letter = static_cast<decltype(letter)>(fgetc(fileCode));
					}
					if (m_checker::typeIndex::function == checker.arr[checker.elementNum - 1].type) {
						fprintf(fileComp, "%s(%s);", checker.arr[checker.elementNum - 1].name, checker.arr[checker.elementNum - 1].param);
					}

					if (nullptr != checker.arr[checker.elementNum - 1].name) {
						delete[] checker.arr[checker.elementNum - 1].name;
						checker.arr[checker.elementNum - 1].name = nullptr;
					}
					if (nullptr != checker.arr[checker.elementNum - 1].param) {
						delete[] checker.arr[checker.elementNum - 1].param;
						checker.arr[checker.elementNum - 1].param = nullptr;
					}
					vErase(&checker);

					break;
			}


			letter = static_cast<decltype(letter)>(fgetc(fileCode));
		}
		fclose(fileCode);
		fclose(fileComp);
	}

	#pragma endregion

	return 0;
}
