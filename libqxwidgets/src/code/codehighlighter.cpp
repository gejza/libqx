#include "codehighlighter.h"

#include <QMultiHash>

namespace qx {
namespace code {

using LanguageData = QMultiHash<char, QLatin1String>;

/**********************************************************/
/* C/C++ Data *********************************************/
/**********************************************************/
void loadCppData(LanguageData &typess,
                 LanguageData &keywordss,
                 LanguageData &builtins,
                 LanguageData &literalss,
                 LanguageData &others);

/**********************************************************/
/* Shell Data *********************************************/
/**********************************************************/
void loadShellData(LanguageData &types,
                   LanguageData &keywords,
                   LanguageData &builtin,
                   LanguageData &literals,
                   LanguageData &other);

/**********************************************************/
/* JS Data *********************************************/
/**********************************************************/
void loadJSData(LanguageData &types,
                LanguageData &keywords,
                LanguageData &builtin,
                LanguageData &literals,
                LanguageData &other);

/********************************************************/
/***   SQL DATA      ************************************/
/********************************************************/
void loadSQLData(LanguageData &types,
                 LanguageData &keywords,
                 LanguageData &builtin,
                 LanguageData &literals,
                 LanguageData &other);

/********************************************************/
/***   JSON DATA      ***********************************/
/********************************************************/
void loadJSONData(LanguageData &types,
                  LanguageData &keywords,
                  LanguageData &builtin,
                  LanguageData &literals,
                  LanguageData &other);

/********************************************************/
/***   YAML DATA  ***************************************/
/********************************************************/
void loadYAMLData(LanguageData &types,
                  LanguageData &keywords,
                  LanguageData &builtin,
                  LanguageData &literals,
                  LanguageData &other);

static QHash<SourceHighliter::Token, QTextCharFormat> formats()
{
    QHash<SourceHighliter::Token, QTextCharFormat> _formats;

    QTextCharFormat defaultFormat = QTextCharFormat();

    _formats[SourceHighliter::Token::CodeBlock] = defaultFormat;
    _formats[SourceHighliter::Token::CodeKeyWord] = defaultFormat;
    _formats[SourceHighliter::Token::CodeString] = defaultFormat;
    _formats[SourceHighliter::Token::CodeComment] = defaultFormat;
    _formats[SourceHighliter::Token::CodeType] = defaultFormat;
    _formats[SourceHighliter::Token::CodeOther] = defaultFormat;
    _formats[SourceHighliter::Token::CodeNumLiteral] = defaultFormat;
    _formats[SourceHighliter::Token::CodeBuiltIn] = defaultFormat;

    return _formats;
}

static QHash<SourceHighliter::Token, QTextCharFormat> monokai()
{
    QHash<SourceHighliter::Token, QTextCharFormat> _formats = formats();

    _formats[SourceHighliter::Token::CodeBlock].setForeground(QColor(227, 226, 214));
    _formats[SourceHighliter::Token::CodeKeyWord].setForeground(QColor(249, 38, 114));
    _formats[SourceHighliter::Token::CodeString].setForeground(QColor(230, 219, 116));
    _formats[SourceHighliter::Token::CodeComment].setForeground(QColor(117, 113, 94));
    _formats[SourceHighliter::Token::CodeType].setForeground(QColor(102, 217, 239));
    _formats[SourceHighliter::Token::CodeOther].setForeground(QColor(249, 38, 114));
    _formats[SourceHighliter::Token::CodeNumLiteral].setForeground(QColor(174, 129, 255));
    _formats[SourceHighliter::Token::CodeBuiltIn].setForeground(QColor(166, 226, 46));

    return _formats;
}

SourceHighliter::SourceHighliter(QTextDocument *doc)
    : QSyntaxHighlighter(doc),
    _language(CodeCpp)
{
    initFormats();
    _formats = monokai();
    rehighlight();
}

void SourceHighliter::initFormats() {
    /****************************************
     * Formats for syntax highlighting
     ***************************************/

    QTextCharFormat format = QTextCharFormat();

    _formats[Token::CodeBlock] = format;
    format = QTextCharFormat();

    format.setForeground(QColor("#F92672"));
    _formats[Token::CodeKeyWord] = format;
    format = QTextCharFormat();

    format.setForeground(QColor("#a39b4e"));
    _formats[Token::CodeString] = format;
    format = QTextCharFormat();

    format.setForeground(QColor("#75715E"));
    _formats[Token::CodeComment] = format;
    format = QTextCharFormat();

    format.setForeground(QColor("#54aebf"));
    _formats[Token::CodeType] = format;

    format = QTextCharFormat();
    format.setForeground(QColor("#db8744"));
    _formats[Token::CodeOther] = format;

    format = QTextCharFormat();
    format.setForeground(QColor("#AE81FF"));
    _formats[Token::CodeNumLiteral] = format;

    format = QTextCharFormat();
    format.setForeground(QColor("#018a0f"));
    _formats[Token::CodeBuiltIn] = format;
}

void SourceHighliter::setCurrentLanguage(Language language) {
    if (language != _language)
        _language = language;
}

SourceHighliter::Language SourceHighliter::currentLanguage() {
    return _language;
}

void SourceHighliter::highlightBlock(const QString &text)
{
    if (currentBlock() == document()->firstBlock()) {
        setCurrentBlockState(_language);
    } else {
        previousBlockState() == _language ?
            setCurrentBlockState(_language) :
            setCurrentBlockState(_language + 1);
    }

    highlightSyntax(text);
}

/**
 * @brief Does the code syntax highlighting
 * @param text
 */
void SourceHighliter::highlightSyntax(const QString &text)
{
    if (text.isEmpty()) return;

    const auto textLen = text.length();

    QChar comment;
    bool isCSS = false;
    bool isYAML = false;
    bool isMake = false;
    bool isAsm = false;
    bool isSQL = false;

    LanguageData keywords{},
        others{},
        types{},
        builtin{},
        literals{};

    switch (currentBlockState()) {
    case CodeCpp :
    case CodeCppComment :
        loadCppData(types, keywords, builtin, literals, others);
        break;
    case CodeJs :
    case CodeJsComment :
        loadJSData(types, keywords, builtin, literals, others);
        break;
    case CodeBash :
        loadShellData(types, keywords, builtin, literals, others);
        comment = QLatin1Char('#');
        break;
    case CodeSQL :
        isSQL = true;
        loadSQLData(types, keywords, builtin, literals, others);
        break;
    case CodeJSON :
        loadJSONData(types, keywords, builtin, literals, others);
        break;
    case CodeXML :
        xmlHighlighter(text);
        return;
    case CodeYAML:
        isYAML = true;
        loadYAMLData(types, keywords, builtin, literals, others);
        comment = QLatin1Char('#');
        break;
    case CodeINI:
        comment = QLatin1Char('#');
        break;
    default:
        break;
    }

    // keep the default code block format
    // this statement is very slow
    // TODO: do this formatting when necessary instead of
    // applying it to the whole block in the beginning
    setFormat(0, textLen, _formats[CodeBlock]);

    auto applyCodeFormat =
        [this](int i, const LanguageData &data,
               const QString &text, const QTextCharFormat &fmt) -> int {
        // check if we are at the beginning OR if this is the start of a word
        if (i == 0 || (!text.at(i - 1).isLetterOrNumber() &&
                       text.at(i-1) != QLatin1Char('_'))) {
            const auto wordList = data.values(text.at(i).toLatin1());
            for (const QLatin1String &word : wordList) {
                // we have a word match check
                // 1. if we are at the end
                // 2. if we have a complete word
                if (word == strMidRef(text, i, word.size()) &&
                    (i + word.size() == text.length() ||
                     (!text.at(i + word.size()).isLetterOrNumber() &&
                      text.at(i + word.size()) != QLatin1Char('_')))) {
                    setFormat(i, word.size(), fmt);
                    i += word.size();
                }
            }
        }
        return i;
    };

    const QTextCharFormat &formatType = _formats[CodeType];
    const QTextCharFormat &formatKeyword = _formats[CodeKeyWord];
    const QTextCharFormat &formatComment = _formats[CodeComment];
    const QTextCharFormat &formatNumLit = _formats[CodeNumLiteral];
    const QTextCharFormat &formatBuiltIn = _formats[CodeBuiltIn];
    const QTextCharFormat &formatOther = _formats[CodeOther];

    for (int i = 0; i < textLen; ++i) {

        if (currentBlockState() % 2 != 0) goto Comment;

        while (i < textLen && !text[i].isLetter()) {
            if (text[i].isSpace()) {
                ++i;
                //make sure we don't cross the bound
                if (i == textLen) return;
                if (text[i].isLetter()) break;
                else continue;
            }
            //inline comment
            if (comment.isNull() && text[i] == QLatin1Char('/')) {
                if((i+1) < textLen){
                    if(text[i+1] == QLatin1Char('/')) {
                        setFormat(i, textLen, formatComment);
                        return;
                    } else if(text[i+1] == QLatin1Char('*')) {
                    Comment:
                        int next = text.indexOf(QLatin1String("*/"));
                        if (next == -1) {
                            //we didn't find a comment end.
                            //Check if we are already in a comment block
                            if (currentBlockState() % 2 == 0)
                                setCurrentBlockState(currentBlockState() + 1);
                            setFormat(i, textLen,  formatComment);
                            return;
                        } else {
                            //we found a comment end
                            //mark this block as code if it was previously comment
                            //first check if the comment ended on the same line
                            //if modulo 2 is not equal to zero, it means we are in a comment
                            //-1 will set this block's state as language
                            if (currentBlockState() % 2 != 0) {
                                setCurrentBlockState(currentBlockState() - 1);
                            }
                            next += 2;
                            setFormat(i, next - i,  formatComment);
                            i = next;
                            if (i >= textLen) return;
                        }
                    }
                }
            } else if (isSQL && comment.isNull() && text[i] == QLatin1Char('-')) {
                if((i+1) < textLen){
                    if(text[i+1] == QLatin1Char('-')) {
                        setFormat(i, textLen, formatComment);
                        return;
                    }
                }
            } else if (text[i] == comment) {
                setFormat(i, textLen, formatComment);
                i = textLen;
                //integer literal
            } else if (text[i].isNumber()) {
                i = highlightNumericLiterals(text, i);
                //string literals
            } else if (text[i] == QLatin1Char('\"')) {
                i = highlightStringLiterals('\"', text, i);
            }  else if (text[i] == QLatin1Char('\'')) {
                i = highlightStringLiterals('\'', text, i);
            }
            if (i >= textLen) {
                break;
            }
            ++i;
        }

        const int pos = i;

        if (i == textLen || !text[i].isLetter()) continue;

        /* Highlight Types */
        i = applyCodeFormat(i, types, text, formatType);
        /************************************************
         next letter is usually a space, in that case
         going forward is useless, so continue;
         We can ++i here and go to the beginning of the next word
         so that the next formatter can check for formatting but this will
         cause problems in case the next word is also of 'Type' or the current
         type(keyword/builtin). We can work around it and reset the value of i
         in the beginning of the loop to the word's first letter but I am not
         sure about its efficiency yet.
         ************************************************/
        if (i == textLen || !text[i].isLetter()) continue;

        /* Highlight Keywords */
        i = applyCodeFormat(i, keywords, text, formatKeyword);
        if (i == textLen || !text[i].isLetter()) continue;

        /* Highlight Literals (true/false/NULL,nullptr) */
        i = applyCodeFormat(i, literals, text, formatNumLit);
        if (i == textLen || !text[i].isLetter()) continue;

        /* Highlight Builtin library stuff */
        i = applyCodeFormat(i, builtin, text, formatBuiltIn);
        if (i == textLen || !text[i].isLetter()) continue;

        /* Highlight other stuff (preprocessor etc.) */
        if (( i == 0 || !text.at(i-1).isLetter()) && others.contains(text[i].toLatin1())) {
            const QList<QLatin1String> wordList = others.values(text[i].toLatin1());
            for(const QLatin1String &word : wordList) {
                if (word == strMidRef(text, i, word.size()) // we have a word match
                    &&
                    (i + word.size() == text.length() // check if we are at the end
                     ||
                     !text.at(i + word.size()).isLetter()) //OR if we have a complete word
                    ) {
                    currentBlockState() == CodeCpp ?
                        setFormat(i - 1, word.size() + 1, formatOther) :
                        setFormat(i, word.size(), formatOther);
                    i += word.size();
                }
            }
        }

        //we were unable to find any match, lets skip this word
        if (pos == i) {
            int count = i;
            while (count < textLen) {
                if (!text[count].isLetter()) break;
                ++count;
            }
            i = count;
        }
    }

    if (isCSS) cssHighlighter(text);
    if (isYAML) ymlHighlighter(text);
}

/**
 * @brief Highlight string literals in code
 * @param strType str type i.e., ' or "
 * @param text the text being scanned
 * @param i pos of i in loop
 * @return pos of i after the string
 */
int SourceHighliter::highlightStringLiterals(const QChar strType, const QString &text, int i) {
    setFormat(i, 1,  _formats[CodeString]);
    ++i;

    while (i < text.length()) {
        //look for string end
        //make sure it's not an escape seq
        if (text.at(i) == strType && text.at(i-1) != QLatin1Char('\\')) {
            setFormat(i, 1,  _formats[CodeString]);
            ++i;
            break;
        }
        //look for escape sequence
        if (text.at(i) == QLatin1Char('\\') && (i+1) < text.length()) {
            int len = 0;
            switch(text.at(i+1).toLatin1()) {
            case 'a':
            case 'b':
            case 'e':
            case 'f':
            case 'n':
            case 'r':
            case 't':
            case 'v':
            case '\'':
            case '"':
            case '\\':
            case '\?':
                //2 because we have to highlight \ as well as the following char
                len = 2;
                break;
            //octal esc sequence \123
            case '0':
            case '1':
            case '2':
            case '3':
            case '4':
            case '5':
            case '6':
            case '7':
            {
                if (i + 4 <= text.length()) {
                    bool isCurrentOctal = true;
                    if (!isOctal(text.at(i+2).toLatin1())) {
                        isCurrentOctal = false;
                        break;
                    }
                    if (!isOctal(text.at(i+3).toLatin1())) {
                        isCurrentOctal = false;
                        break;
                    }
                    len = isCurrentOctal ? 4 : 0;
                }
                break;
            }
            //hex numbers \xFA
            case 'x':
            {
                if (i + 3 <= text.length()) {
                    bool isCurrentHex = true;
                    if (!isHex(text.at(i+2).toLatin1())) {
                        isCurrentHex = false;
                        break;
                    }
                    if (!isHex(text.at(i+3).toLatin1())) {
                        isCurrentHex = false;
                        break;
                    }
                    len = isCurrentHex ? 4 : 0;
                }
                break;
            }
            //TODO: implement unicode code point escaping
            default:
                break;
            }

            //if len is zero, that means this wasn't an esc seq
            //increment i so that we skip this backslash
            if (len == 0) {
                setFormat(i, 1,  _formats[CodeString]);
                ++i;
                continue;
            }

            setFormat(i, len, _formats[CodeNumLiteral]);
            i += len;
            continue;
        }
        setFormat(i, 1,  _formats[CodeString]);
        ++i;
    }
    return i;
}

/**
 * @brief Highlight number literals in code
 * @param text the text being scanned
 * @param i pos of i in loop
 * @return pos of i after the number
 */
int SourceHighliter::highlightNumericLiterals(const QString &text, int i)
{
    bool isPreAllowed = false;
    if (i == 0) isPreAllowed = true;
    else {
        //these values are allowed before a number
        switch(text.at(i - 1).toLatin1()) {
        //css number
        case ':':
            break;
        case '$':
            break;
        case '[':
        case '(':
        case '{':
        case ' ':
        case ',':
        case '=':
        case '+':
        case '-':
        case '*':
        case '/':
        case '%':
        case '<':
        case '>':
            isPreAllowed = true;
            break;
        }
    }

    if (!isPreAllowed) return i;

    const int start = i;

    if ((i+1) >= text.length()) {
        setFormat(i, 1, _formats[CodeNumLiteral]);
        return ++i;
    }

    ++i;
    //hex numbers highlighting (only if there's a preceding zero)
    if (text.at(i) == QChar('x') && text.at(i - 1) == QChar('0'))
        ++i;

    while (i < text.length()) {
        if (!text.at(i).isNumber() && text.at(i) != QChar('.') &&
            text.at(i) != QChar('e')) //exponent
            break;
        ++i;
    }

    bool isPostAllowed = false;
    if (i == text.length()) {
        //cant have e at the end
        if (text.at(i - 1) != QChar('e'))
            isPostAllowed = true;
    } else {
        //these values are allowed after a number
        switch(text.at(i).toLatin1()) {
        case ']':
        case ')':
        case '}':
        case ' ':
        case ',':
        case '=':
        case '+':
        case '-':
        case '*':
        case '/':
        case '%':
        case '>':
        case '<':
        case ';':
            isPostAllowed = true;
            break;
        // for 100u, 1.0F
        case 'p':
            break;
        case 'e':
            break;
        case 'u':
        case 'l':
        case 'f':
        case 'U':
        case 'L':
        case 'F':
            if (i + 1 == text.length() || !text.at(i+1).isLetterOrNumber()) {
                isPostAllowed = true;
                ++i;
            }
            break;
        }
    }
    if (isPostAllowed) {
        int end = i;
        setFormat(start, end - start, _formats[CodeNumLiteral]);
    }
    //decrement so that the index is at the last number, not after it
    return --i;
}

/**
 * @brief The YAML highlighter
 * @param text
 * @details This function post processes a line after the main syntax
 * highlighter has run for additional highlighting. It does these things
 *
 * If the current line is a comment, skip it
 *
 * Highlight all the words that have a colon after them as 'keyword' except:
 * If the word is a string, skip it.
 * If the colon is in between a path, skip it (C:\)
 *
 * Once the colon is found, the function will skip every character except 'h'
 *
 * If an h letter is found, check the next 4/5 letters for http/https and
 * highlight them as a link (underlined)
 */
void SourceHighliter::ymlHighlighter(const QString &text) {
    if (text.isEmpty()) return;
    const auto textLen = text.length();
    bool colonNotFound = false;

    //if this is a comment don't do anything and just return
    if (text.trimmed().at(0) == QLatin1Char('#'))
        return;

    for (int i = 0; i < textLen; ++i) {
        if (!text.at(i).isLetter()) continue;

        if (colonNotFound && text.at(i) != QLatin1Char('h')) continue;

        //we found a string literal, skip it
        if (i != 0 && (text.at(i-1) == QLatin1Char('"') || text.at(i-1) == QLatin1Char('\''))) {
            const int next = text.indexOf(text.at(i-1), i);
            if (next == -1) break;
            i = next;
            continue;
        }

        const int colon = text.indexOf(QLatin1Char(':'), i);

        //if colon isn't found, we set this true
        if (colon == -1) colonNotFound = true;

        if (!colonNotFound) {
            //if the line ends here, format and return
            if (colon+1 == textLen) {
                setFormat(i, colon - i, _formats[CodeKeyWord]);
                return;
            } else {
                //colon is found, check if it isn't some path or something else
                if (!(text.at(colon+1) == QLatin1Char('\\') && text.at(colon+1) == QLatin1Char('/'))) {
                    setFormat(i, colon - i, _formats[CodeKeyWord]);
                }
            }
        }

        //underlined links
        if (text.at(i) == QLatin1Char('h')) {
            if (strMidRef(text, i, 5) == QLatin1String("https") ||
                strMidRef(text, i, 4) == QLatin1String("http")) {
                int space = text.indexOf(QChar(' '), i);
                if (space == -1) space = textLen;
                QTextCharFormat f = _formats[CodeString];
                f.setUnderlineStyle(QTextCharFormat::SingleUnderline);
                setFormat(i, space - i, f);
                i = space;
            }
        }
    }
}

void SourceHighliter::cssHighlighter(const QString &text)
{
    if (text.isEmpty()) return;
    const auto textLen = text.length();
    for (int i = 0; i<textLen; ++i) {
        if (text[i] == QLatin1Char('.') || text[i] == QLatin1Char('#')) {
            if (i+1 >= textLen) return;
            if (text[i + 1].isSpace() || text[i+1].isNumber()) continue;
            int space = text.indexOf(QLatin1Char(' '), i);
            if (space < 0) {
                space = text.indexOf('{');
                if (space < 0) {
                    space = textLen;
                }
            }
            setFormat(i, space - i, _formats[CodeKeyWord]);
            i = space;
        } else if (text[i] == QLatin1Char('c')) {
            if (strMidRef(text, i, 5) == QLatin1String("color")) {
                i += 5;
                int colon = text.indexOf(QLatin1Char(':'), i);
                if (colon < 0) continue;
                i = colon;
                i++;
                while(i < textLen) {
                    if (!text[i].isSpace()) break;
                    i++;
                }
                int semicolon = text.indexOf(QLatin1Char(';'));
                if (semicolon < 0) semicolon = textLen;
                const QString color = text.mid(i, semicolon-i);
                QTextCharFormat f = _formats[CodeBlock];
                QColor c(color);
                if (color.startsWith(QLatin1String("rgb"))) {
                    int t = text.indexOf(QLatin1Char('('), i);
                    int rPos = text.indexOf(QLatin1Char(','), t);
                    int gPos = text.indexOf(QLatin1Char(','), rPos+1);
                    int bPos = text.indexOf(QLatin1Char(')'), gPos);
                    if (rPos > -1 && gPos > -1 && bPos > -1) {
                        const auto r = strMidRef(text, t+1, rPos - (t+1));
                        const auto g = strMidRef(text, rPos+1, gPos - (rPos + 1));
                        const auto b = strMidRef(text, gPos+1, bPos - (gPos+1));
                        c.setRgb(r.toInt(), g.toInt(), b.toInt());
                    } else {
                        c = _formats[CodeBlock].background().color();
                    }
                }

                if (!c.isValid()) {
                    continue;
                }

                int lightness{};
                QColor foreground;
                //really dark
                if (c.lightness() <= 20) {
                    foreground = Qt::white;
                } else if (c.lightness() > 20 && c.lightness() <= 51){
                    foreground = QColor("#ccc");
                } else if (c.lightness() > 51 && c.lightness() <= 78){
                    foreground = QColor("#bbb");
                } else if (c.lightness() > 78 && c.lightness() <= 110){
                    foreground = QColor("#bbb");
                } else if (c.lightness() > 127) {
                    lightness = c.lightness() + 100;
                    foreground = c.darker(lightness);
                }
                else {
                    lightness = c.lightness() + 100;
                    foreground = c.lighter(lightness);
                }

                f.setBackground(c);
                f.setForeground(foreground);
                setFormat(i, semicolon - i, QTextCharFormat()); //clear prev format
                setFormat(i, semicolon - i, f);
                i = semicolon;
            }
        }
    }
}


void SourceHighliter::xmlHighlighter(const QString &text) {
    if (text.isEmpty()) return;
    const auto textLen = text.length();

    setFormat(0, textLen, _formats[CodeBlock]);

    for (int i = 0; i < textLen; ++i) {
        if (text[i] == QLatin1Char('<') && text[i+1] != QLatin1Char('!')) {

            const int found = text.indexOf(QLatin1Char('>'), i);
            if (found > 0) {
                ++i;
                if (text[i] == QLatin1Char('/')) ++i;
                setFormat(i, found - i, _formats[CodeKeyWord]);
            }
        }

        if (text[i] == QLatin1Char('=')) {
            int lastSpace = text.lastIndexOf(QLatin1Char(' '), i);
            if (lastSpace == i-1) lastSpace = text.lastIndexOf(QLatin1Char(' '), i-2);
            if (lastSpace > 0) {
                setFormat(lastSpace, i - lastSpace, _formats[CodeBuiltIn]);
            }
        }

        if (text[i] == QLatin1Char('\"')) {
            const int pos = i;
            int cnt = 1;
            ++i;
            //bound check
            if ( (i+1) >= textLen) return;
            while (i < textLen) {
                if (text[i] == QLatin1Char('\"')) {
                    ++cnt;
                    ++i;
                    break;
                }
                ++i; ++cnt;
                //bound check
                if ( (i+1) >= textLen) {
                    ++cnt;
                    break;
                }
            }
            setFormat(pos, cnt, _formats[CodeString]);
        }
    }
}

/**********************************************************/
/* C/C++ Data *********************************************/
/**********************************************************/

static bool cppDataInitialized = false;
static LanguageData cpp_keywords;
static LanguageData cpp_types;
static LanguageData cpp_builtin;
static LanguageData cpp_literals;
static LanguageData cpp_other;
void initCppData() {
    cpp_keywords = LanguageData{
                                {('a'), QLatin1String("alignas")},
                                {('a'), QLatin1String("alignof")},
                                {('a'), QLatin1String("and")},
                                {('a'), QLatin1String("and_eq")},
                                {('a'), QLatin1String("asm")},
                                {('b'), QLatin1String("bit_and")},
                                {('b'), QLatin1String("bit_or")},
                                {('b'), QLatin1String("break")},
                                {('c'), QLatin1String("case")},
                                {('c'), QLatin1String("catch")},
                                {('c'), QLatin1String("compl")},
                                {('c'), QLatin1String("concept")},
                                {('c'), QLatin1String("const")},
                                {('c'), QLatin1String("constinit")},
                                {('c'), QLatin1String("constexpr")},
                                {('c'), QLatin1String("consteval")},
                                {('c'), QLatin1String("const_cast")},
                                {('c'), QLatin1String("continue")},
                                {('c'), QLatin1String("co_await")},
                                {('c'), QLatin1String("co_return")},
                                {('c'), QLatin1String("co_yield")},
                                {('d'), QLatin1String("decltype")},
                                {('d'), QLatin1String("default")},
                                {('d'), QLatin1String("delete")},
                                {('d'), QLatin1String("do")},
                                {('d'), QLatin1String("dynamic_cast")},
                                {('e'), QLatin1String("else")},
                                {('e'), QLatin1String("explicit")},
                                {('e'), QLatin1String("export")},
                                {('e'), QLatin1String("extern")},
                                {('f'), QLatin1String("for")},
                                {('f'), QLatin1String("friend")},
                                {('g'), QLatin1String("goto")},
                                {('i'), QLatin1String("if")},
                                {('i'), QLatin1String("inline")},
                                {('m'), QLatin1String("mutable")},
                                {('n'), QLatin1String("new")},
                                {('n'), QLatin1String("not")},
                                {('n'), QLatin1String("not_eq")},
                                {('n'), QLatin1String("noexcept")},
                                {('o'), QLatin1String("or")},
                                {('o'), QLatin1String("or_eq")},
                                {('o'), QLatin1String("operator")},
                                {('p'), QLatin1String("private")},
                                {('p'), QLatin1String("protected")},
                                {('p'), QLatin1String("public")},
                                {('r'), QLatin1String("register")},
                                {('r'), QLatin1String("reinterpret_cast")},
                                {('r'), QLatin1String("requires")},
                                {('r'), QLatin1String("return")},
                                {('s'), QLatin1String("signal")},
                                {('s'), QLatin1String("sizeof")},
                                {('s'), QLatin1String("slot")},
                                {('s'), QLatin1String("static")},
                                {('s'), QLatin1String("static_assert")},
                                {('s'), QLatin1String("static_cast")},
                                {('s'), QLatin1String("switch")},
                                {('t'), QLatin1String("template")},
                                {('t'), QLatin1String("this")},
                                {('t'), QLatin1String("thread_local")},
                                {('t'), QLatin1String("throw")},
                                {('t'), QLatin1String("try")},
                                {('t'), QLatin1String("typeid")},
                                {('t'), QLatin1String("typedef")},
                                {('t'), QLatin1String("typename")},
                                {('u'), QLatin1String("using")},
                                {('v'), QLatin1String("volatile")},
                                {('w'), QLatin1String("while")},
                                {('x'), QLatin1String("xor")},
                                {('x'), QLatin1String("xor_eq")}};

    cpp_types = {
                 {('a'), QLatin1String("auto")},
                 {('b'), QLatin1String("bool")},
                 {('c'), QLatin1String("char")},
                 {('c'), QLatin1String("char8_t")},
                 {('c'), QLatin1String("char16_t")},
                 {('c'), QLatin1String("char32_t")},
                 {('c'), QLatin1String("class")},
                 {('d'), QLatin1String("double")},
                 {('e'), QLatin1String("enum")},
                 {('f'), QLatin1String("float")},
                 {('i'), QLatin1String("int")},
                 {('i'), QLatin1String("int8_t")},
                 {('i'), QLatin1String("int16_t")},
                 {('i'), QLatin1String("int32_t")},
                 {('i'), QLatin1String("int64_t")},
                 {('i'), QLatin1String("int_fast8_t")},
                 {('i'), QLatin1String("int_fast16_t")},
                 {('i'), QLatin1String("int_fast32_t")},
                 {('i'), QLatin1String("int_fast64_t")},
                 {('i'), QLatin1String("intmax_t")},
                 {('i'), QLatin1String("intptr_t")},
                 {('l'), QLatin1String("long")},
                 {('n'), QLatin1String("namespace")},
                 {('Q'), QLatin1String("QHash")},
                 {('Q'), QLatin1String("QList")},
                 {('Q'), QLatin1String("QMap")},
                 {('Q'), QLatin1String("QString")},
                 {('Q'), QLatin1String("QVector")},
                 {('s'), QLatin1String("short")},
                 {('s'), QLatin1String("size_t")},
                 {('s'), QLatin1String("signed")},
                 {('s'), QLatin1String("struct")},
                 {('s'), QLatin1String("ssize_t")},
                 {('u'), QLatin1String("uint8_t")},
                 {('u'), QLatin1String("uint16_t")},
                 {('u'), QLatin1String("uint32_t")},
                 {('u'), QLatin1String("uint64_t")},
                 {('u'), QLatin1String("uint_fast8_t")},
                 {('u'), QLatin1String("uint_fast16_t")},
                 {('u'), QLatin1String("uint_fast32_t")},
                 {('u'), QLatin1String("uint_fast64_t")},
                 {('u'), QLatin1String("uint_least8_t")},
                 {('u'), QLatin1String("uint_least16_t")},
                 {('u'), QLatin1String("uint_least32_t")},
                 {('u'), QLatin1String("uint_least64_t")},
                 {('u'), QLatin1String("uintmax_t")},
                 {('u'), QLatin1String("uintptr_t")},
                 {('u'), QLatin1String("unsigned")},
                 {('u'), QLatin1String("union")},
                 {('v'), QLatin1String("void")},
                 {('w'), QLatin1String("wchar_t")}};

    cpp_literals = {
        {('f'), QLatin1String("false")},
        {('n'), QLatin1String("nullptr")},
        {('N'), QLatin1String("NULL")},
        {('t'), QLatin1String("true")}
    };

    cpp_builtin = {
        {('s'), QLatin1String("std")},
        {('s'), QLatin1String("string")},
        {('w'), QLatin1String("wstring")},
        {('c'), QLatin1String("cin")},
        {('c'), QLatin1String("cout")},
        {('c'), QLatin1String("cerr")},
        {('c'), QLatin1String("clog")},
        {('s'), QLatin1String("stdin")},
        {('s'), QLatin1String("stdout")},
        {('s'), QLatin1String("stderr")},
        {('s'), QLatin1String("stringstream")},
        {('i'), QLatin1String("istringstream")},
        {('o'), QLatin1String("ostringstream")},
        {('a'), QLatin1String("auto_ptr")},
        {('d'), QLatin1String("deque")},
        {('l'), QLatin1String("list")},
        {('q'), QLatin1String("queue")},
        {('s'), QLatin1String("stack")},
        {('v'), QLatin1String("vector")},
        {('m'), QLatin1String("map")},
        {('s'), QLatin1String("set")},
        {('b'), QLatin1String("bitset")},
        {('m'), QLatin1String("multiset")},
        {('m'), QLatin1String("multimap")},
        {('u'), QLatin1String("unordered_set")},
        {('u'), QLatin1String("unordered_map")},
        {('u'), QLatin1String("unordered_multiset")},
        {('u'), QLatin1String("unordered_multimap")},
        {('a'), QLatin1String("array")},
        {('s'), QLatin1String("shared_ptr")},
        {('a'), QLatin1String("abort")},
        {('t'), QLatin1String("terminate")},
        {('a'), QLatin1String("abs")},
        {('a'), QLatin1String("acos")},
        {('a'), QLatin1String("asin")},
        {('a'), QLatin1String("atan2")},
        {('a'), QLatin1String("atan")},
        {('c'), QLatin1String("calloc")},
        {('c'), QLatin1String("ceil")},
        {('c'), QLatin1String("cosh")},
        {('c'), QLatin1String("cos")},
        {('e'), QLatin1String("exit")},
        {('e'), QLatin1String("exp")},
        {('f'), QLatin1String("fabs")},
        {('f'), QLatin1String("floor")},
        {('f'), QLatin1String("fmod")},
        {('f'), QLatin1String("fprintf")},
        {('f'), QLatin1String("fputs")},
        {('f'), QLatin1String("free")},
        {('f'), QLatin1String("frexp")},
        {('f'), QLatin1String("fscanf")},
        {('f'), QLatin1String("future")},
        {('i'), QLatin1String("isalnum")},
        {('i'), QLatin1String("isalpha")},
        {('i'), QLatin1String("iscntrl")},
        {('i'), QLatin1String("isdigit")},
        {('i'), QLatin1String("isgraph")},
        {('i'), QLatin1String("islower")},
        {('i'), QLatin1String("isprint")},
        {('i'), QLatin1String("ispunct")},
        {('i'), QLatin1String("isspace")},
        {('i'), QLatin1String("isupper")},
        {('i'), QLatin1String("isxdigit")},
        {('t'), QLatin1String("tolower")},
        {('t'), QLatin1String("toupper")},
        {('l'), QLatin1String("labs")},
        {('l'), QLatin1String("ldexp")},
        {('l'), QLatin1String("log10")},
        {('l'), QLatin1String("log")},
        {('m'), QLatin1String("malloc")},
        {('r'), QLatin1String("realloc")},
        {('m'), QLatin1String("main")},
        {('m'), QLatin1String("memchr")},
        {('m'), QLatin1String("memcmp")},
        {('m'), QLatin1String("memcpy")},
        {('m'), QLatin1String("memset")},
        {('m'), QLatin1String("modf")},
        {('p'), QLatin1String("pow")},
        {('p'), QLatin1String("printf")},
        {('p'), QLatin1String("putchar")},
        {('p'), QLatin1String("puts")},
        {('s'), QLatin1String("scanf")},
        {('s'), QLatin1String("sinh")},
        {('s'), QLatin1String("sin")},
        {('s'), QLatin1String("snprintf")},
        {('s'), QLatin1String("sprintf")},
        {('s'), QLatin1String("sqrt")},
        {('s'), QLatin1String("sscanf")},
        {('s'), QLatin1String("strcat")},
        {('s'), QLatin1String("strchr")},
        {('s'), QLatin1String("strcmp")},
        {('s'), QLatin1String("strcpy")},
        {('s'), QLatin1String("strcspn")},
        {('s'), QLatin1String("strlen")},
        {('s'), QLatin1String("strncat")},
        {('s'), QLatin1String("strncmp")},
        {('s'), QLatin1String("strncpy")},
        {('s'), QLatin1String("strpbrk")},
        {('s'), QLatin1String("strrchr")},
        {('s'), QLatin1String("strspn")},
        {('s'), QLatin1String("strstr")},
        {('t'), QLatin1String("tanh")},
        {('t'), QLatin1String("tan")},
        {('v'), QLatin1String("vfprintf")},
        {('v'), QLatin1String("vprintf")},
        {('v'), QLatin1String("vsprintf")},
        {('e'), QLatin1String("endl")},
        {('i'), QLatin1String("initializer_list")},
        {('u'), QLatin1String("unique_ptr")},
        {('c'), QLatin1String("complex")},
        {('i'), QLatin1String("imaginary")}
    };

    cpp_other = {
        {('d'), QLatin1String("define")},
        {('e'), QLatin1String("else")},
        {('e'), QLatin1String("elif")},
        {('e'), QLatin1String("endif")},
        {('e'), QLatin1String("error")},
        {('i'), QLatin1String("if")},
        {('i'), QLatin1String("ifdef")},
        {('i'), QLatin1String("ifndef")},
        {('i'), QLatin1String("include")},
        {('l'), QLatin1String("line")},
        {('p'), QLatin1String("pragma")},
        {('P'), QLatin1String("_Pragma")},
        {('u'), QLatin1String("undef")},
        {('w'), QLatin1String("warning")}
    };
}
void loadCppData(LanguageData &typess,
                 LanguageData &keywordss,
                 LanguageData &builtins,
                 LanguageData &literalss,
                 LanguageData &others){
    if (!cppDataInitialized) {
        initCppData();
        cppDataInitialized = true;
    }

    typess = cpp_types;
    keywordss = cpp_keywords;
    builtins = cpp_builtin;
    literalss = cpp_literals;
    others = cpp_other;

}

/**********************************************************/
/* Shell Data *********************************************/
/**********************************************************/

static bool shellDataInitialized = false;
static LanguageData shell_keywords;
static LanguageData shell_types;
static LanguageData shell_literals;
static LanguageData shell_builtin;
static LanguageData shell_other;
void initShellData() {
    shell_keywords = {
        {('i'), QLatin1String("if")},
        {('t'), QLatin1String("then")},
        {('e'), QLatin1String("else")},
        {('e'), QLatin1String("elif")},
        {('f'), QLatin1String("fi")},
        {('f'), QLatin1String("for")},
        {('w'), QLatin1String("while")},
        {('i'), QLatin1String("in")},
        {('d'), QLatin1String("do")},
        {('d'), QLatin1String("done")},
        {('c'), QLatin1String("case")},
        {('e'), QLatin1String("esac")},
        {('f'), QLatin1String("function")}
    };

    shell_types = {};

    shell_literals = {
        {('f'), QLatin1String("false")},
        {('t'), QLatin1String("true")}
    };

    shell_builtin = {
        {('b'), QLatin1String("break")},
        {('c'), QLatin1String("cd")},
        {('c'), QLatin1String("continue")},
        {('e'), QLatin1String("eval")},
        {('e'), QLatin1String("exec")},
        {('e'), QLatin1String("exit")},
        {('e'), QLatin1String("export")},
        {('g'), QLatin1String("getopts")},
        {('h'), QLatin1String("hash")},
        {('p'), QLatin1String("pwd")},
        {('r'), QLatin1String("readonly")},
        {('r'), QLatin1String("return")},
        {('s'), QLatin1String("shift")},
        {('t'), QLatin1String("test")},
        {('t'), QLatin1String("timestrap")},
        {('u'), QLatin1String("umask")},
        {('u'), QLatin1String("unset")},
        {('B'), QLatin1String("Bash")},
        {('a'), QLatin1String("alias")},
        {('b'), QLatin1String("bind")},
        {('b'), QLatin1String("builtin")},
        {('c'), QLatin1String("caller")},
        {('c'), QLatin1String("command")},
        {('d'), QLatin1String("declare")},
        {('e'), QLatin1String("echo")},
        {('e'), QLatin1String("enable")},
        {('h'), QLatin1String("help")},
        {('l'), QLatin1String("let")},
        {('l'), QLatin1String("local")},
        {('l'), QLatin1String("logout")},
        {('m'), QLatin1String("mapfile")},
        {('p'), QLatin1String("printfread")},
        {('r'), QLatin1String("readarray")},
        {('s'), QLatin1String("source")},
        {('t'), QLatin1String("type")},
        {('t'), QLatin1String("typeset")},
        {('u'), QLatin1String("ulimit")},
        {('u'), QLatin1String("unalias")},
        {('m'), QLatin1String("modifiers")},
        {('s'), QLatin1String("set")},
        {('s'), QLatin1String("shopt")},
        {('a'), QLatin1String("autoload")},
        {('b'), QLatin1String("bg")},
        {('b'), QLatin1String("bindkey")},
        {('b'), QLatin1String("bye")},
        {('c'), QLatin1String("cap")},
        {('c'), QLatin1String("chdir")},
        {('c'), QLatin1String("clone")},
        {('c'), QLatin1String("comparguments")},
        {('c'), QLatin1String("compcall")},
        {('c'), QLatin1String("compctl")},
        {('c'), QLatin1String("compdescribe")},
        {('c'), QLatin1String("compfilescompgroups")},
        {('c'), QLatin1String("compquote")},
        {('c'), QLatin1String("comptags")},
        {('c'), QLatin1String("comptry")},
        {('c'), QLatin1String("compvalues")},
        {('d'), QLatin1String("dirs")},
        {('d'), QLatin1String("disable")},
        {('d'), QLatin1String("disown")},
        {('e'), QLatin1String("echotc")},
        {('e'), QLatin1String("echoti")},
        {('e'), QLatin1String("emulatefc")},
        {('f'), QLatin1String("fg")},
        {('f'), QLatin1String("float")},
        {('f'), QLatin1String("functions")},
        {('g'), QLatin1String("getcap")},
        {('g'), QLatin1String("getln")},
        {('h'), QLatin1String("history")},
        {('i'), QLatin1String("integer")},
        {('j'), QLatin1String("jobs")},
        {('k'), QLatin1String("kill")},
        {('l'), QLatin1String("limit")},
        {('l'), QLatin1String("log")},
        {('n'), QLatin1String("noglob")},
        {('p'), QLatin1String("popd")},
        {('p'), QLatin1String("printpushd")},
        {('p'), QLatin1String("pushln")},
        {('r'), QLatin1String("rehash")},
        {('s'), QLatin1String("sched")},
        {('s'), QLatin1String("setcap")},
        {('s'), QLatin1String("setopt")},
        {('s'), QLatin1String("stat")},
        {('s'), QLatin1String("suspend")},
        {('t'), QLatin1String("ttyctl")},
        {('u'), QLatin1String("unfunction")},
        {('u'), QLatin1String("unhash")},
        {('u'), QLatin1String("unlimitunsetopt")},
        {('v'), QLatin1String("vared")},
        {('w'), QLatin1String("wait")},
        {('w'), QLatin1String("whence")},
        {('w'), QLatin1String("where")},
        {('w'), QLatin1String("which")},
        {('z'), QLatin1String("zcompile")},
        {('z'), QLatin1String("zformat")},
        {('z'), QLatin1String("zftp")},
        {('z'), QLatin1String("zle")},
        {('z'), QLatin1String("zmodload")},
        {('z'), QLatin1String("zparseopts")},
        {('z'), QLatin1String("zprof")},
        {('z'), QLatin1String("zpty")},
        {('z'), QLatin1String("zregexparse")},
        {('z'), QLatin1String("zsocket")},
        {('z'), QLatin1String("zstyle")},
        {('z'), QLatin1String("ztcp")},
        {('g'), QLatin1String("git")},
        {('r'), QLatin1String("rm")},
        {('s'), QLatin1String("sudo")},
        {('f'), QLatin1String("fdisk")},
        {('a'), QLatin1String("apt")},
        {('s'), QLatin1String("snap")},
        {('f'), QLatin1String("flatpak")},
        {('s'), QLatin1String("snapcraft")},
        {('y'), QLatin1String("yaourt")},
        {('n'), QLatin1String("nmcli")},
        {('p'), QLatin1String("pacman")},
        {('p'), QLatin1String("pamac")},
        {('f'), QLatin1String("fsck")},
        {('m'), QLatin1String("mount")},
        {('m'), QLatin1String("mkdir")},
        {('m'), QLatin1String("mkswap")},
        {('s'), QLatin1String("sleep")},
        {('l'), QLatin1String("ls")},
        {('w'), QLatin1String("wget")},
        {('k'), QLatin1String("kill")},
        {('k'), QLatin1String("killall")},
        {('g'), QLatin1String("gdb")},
        {('Q'), QLatin1String("QOwnNotes")},
        {('q'), QLatin1String("qownnotes")},
        {('d'), QLatin1String("docker")},
        {('o'), QLatin1String("openssl")},
        {('p'), QLatin1String("php")},
        {('p'), QLatin1String("python")},
        {('p'), QLatin1String("perl")},
        {('g'), QLatin1String("go")},
        {('c'), QLatin1String("curl")}
    };

    shell_other = {};
}

void loadShellData(LanguageData &types,
                   LanguageData &keywords,
                   LanguageData &builtin,
                   LanguageData &literals,
                   LanguageData &other) {
    if (!shellDataInitialized) {
        initShellData();
        shellDataInitialized = true;
    }
    types = shell_types;
    keywords = shell_keywords;
    builtin = shell_builtin;
    literals = shell_literals;
    other = shell_other;

}

/**********************************************************/
/* JS Data *********************************************/
/**********************************************************/
static bool JSDataInitialized = false;
static LanguageData js_keywords;
static LanguageData js_types;
static LanguageData js_literals;
static LanguageData js_builtin;
static LanguageData js_other;
void initJSData() {
    js_keywords = {
        {('i'), QLatin1String("in")},
        {('o'), QLatin1String("of")},
        {('i'), QLatin1String("if")},
        {('f'), QLatin1String("for")},
        {('w'), QLatin1String("while")},
        {('f'), QLatin1String("finally")},
        {('n'), QLatin1String("new")},
        {('f'), QLatin1String("function")},
        {('d'), QLatin1String("do")},
        {('r'), QLatin1String("return")},
        {('v'), QLatin1String("void")},
        {('e'), QLatin1String("else")},
        {('b'), QLatin1String("break")},
        {('c'), QLatin1String("catch")},
        {('i'), QLatin1String("instanceof")},
        {('w'), QLatin1String("with")},
        {('t'), QLatin1String("throw")},
        {('c'), QLatin1String("case")},
        {('d'), QLatin1String("default")},
        {('t'), QLatin1String("try")},
        {('t'), QLatin1String("this")},
        {('s'), QLatin1String("switch")},
        {('c'), QLatin1String("continue")},
        {('t'), QLatin1String("typeof")},
        {('d'), QLatin1String("delete")},
        {('l'), QLatin1String("let")},
        {('y'), QLatin1String("yield")},
        {('c'), QLatin1String("const")},
        {('e'), QLatin1String("export")},
        {('s'), QLatin1String("super")},
        {('d'), QLatin1String("debugger")},
        {('a'), QLatin1String("as")},
        {('a'), QLatin1String("async")},
        {('a'), QLatin1String("await")},
        {('s'), QLatin1String("static")},
        {('i'), QLatin1String("import")},
        {('f'), QLatin1String("from")},
        {('a'), QLatin1String("as")}
    };

    js_types = {
        {('v'), QLatin1String("var")},
        {('c'), QLatin1String("class")},
        {('b'), QLatin1String("byte")},
        {('e'), QLatin1String("enum")},
        {('f'), QLatin1String("float")},
        {('s'), QLatin1String("short")},
        {('l'), QLatin1String("long")},
        {('i'), QLatin1String("int")},
        {('v'), QLatin1String("void")},
        {('b'), QLatin1String("boolean")},
        {('d'), QLatin1String("double")}
    };

    js_literals = {
        {('f'), QLatin1String("false")},
        {('n'), QLatin1String("null")},
        {('t'), QLatin1String("true")},
        {('u'), QLatin1String("undefined")},
        {('N'), QLatin1String("NaN")},
        {('I'), QLatin1String("Infinity")}
    };

    js_builtin = {
        {('e'), QLatin1String("eval")},
        {('i'), QLatin1String("isFinite")},
        {('i'), QLatin1String("isNaN")},
        {('p'), QLatin1String("parseFloat")},
        {('p'), QLatin1String("parseInt")},
        {('d'), QLatin1String("decodeURI")},
        {('d'), QLatin1String("decodeURIComponent")},
        {('e'), QLatin1String("encodeURI")},
        {('e'), QLatin1String("encodeURIComponent")},
        {('e'), QLatin1String("escape")},
        {('u'), QLatin1String("unescape")},
        {('O'), QLatin1String("Object")},
        {('F'), QLatin1String("Function")},
        {('B'), QLatin1String("Boolean")},
        {('E'), QLatin1String("Error")},
        {('E'), QLatin1String("EvalError")},
        {('I'), QLatin1String("InternalError")},
        {('R'), QLatin1String("RangeError")},
        {('R'), QLatin1String("ReferenceError")},
        {('S'), QLatin1String("StopIteration")},
        {('S'), QLatin1String("SyntaxError")},
        {('T'), QLatin1String("TypeError")},
        {('U'), QLatin1String("URIError")},
        {('N'), QLatin1String("Number")},
        {('M'), QLatin1String("Math")},
        {('D'), QLatin1String("Date")},
        {('S'), QLatin1String("String")},
        {('R'), QLatin1String("RegExp")},
        {('A'), QLatin1String("Array")},
        {('F'), QLatin1String("Float32Array")},
        {('F'), QLatin1String("Float64Array")},
        {('I'), QLatin1String("Int16Array")},
        {('I'), QLatin1String("Int32Array")},
        {('I'), QLatin1String("Int8Array")},
        {('U'), QLatin1String("Uint16Array")},
        {('U'), QLatin1String("Uint32Array")},
        {('U'), QLatin1String("Uint8Array")},
        {('U'), QLatin1String("Uint8ClampedArray")},
        {('A'), QLatin1String("ArrayBuffer")},
        {('D'), QLatin1String("DataView")},
        {('J'), QLatin1String("JSON")},
        {('I'), QLatin1String("Intl")},
        {('a'), QLatin1String("arguments")},
        {('r'), QLatin1String("require")},
        {('m'), QLatin1String("module")},
        {('c'), QLatin1String("console")},
        {('w'), QLatin1String("window")},
        {('d'), QLatin1String("document")},
        {('S'), QLatin1String("Symbol")},
        {('S'), QLatin1String("Set")},
        {('M'), QLatin1String("Map")},
        {('W'), QLatin1String("WeakSet")},
        {('W'), QLatin1String("WeakMap")},
        {('P'), QLatin1String("Proxy")},
        {('R'), QLatin1String("Reflect")},
        {('P'), QLatin1String("Promise")}
    };

    js_other = {};
}

void loadJSData(LanguageData &types,
                LanguageData &keywords,
                LanguageData &builtin,
                LanguageData &literals,
                LanguageData &other) {
    if (!JSDataInitialized) {
        initJSData();
        JSDataInitialized = true;
    }
    types = js_types;
    keywords = js_keywords;
    builtin = js_builtin;
    literals = js_literals;
    other = js_other;
}

/********************************************************/
/***   SQL DATA      ************************************/
/********************************************************/
static bool sqlDataInitialized = false;
static LanguageData sql_keywords;
static LanguageData sql_types;
static LanguageData sql_literals;
static LanguageData sql_builtin;
static LanguageData sql_other;
void initSQLData() {
    sql_keywords = {
        {('A'), QLatin1String("ACTION")},
        {('A'), QLatin1String("ADD")},
        {('A'), QLatin1String("AFTER")},
        {('A'), QLatin1String("ALGORITHM")},
        {('A'), QLatin1String("ALL")},
        {('A'), QLatin1String("ALTER")},
        {('A'), QLatin1String("ANALYZE")},
        {('A'), QLatin1String("ANY")},
        {('A'), QLatin1String("APPLY")},
        {('A'), QLatin1String("AS")},
        {('A'), QLatin1String("ASC")},
        {('A'), QLatin1String("AUTHORIZATION")},
        {('A'), QLatin1String("AUTO_INCREMENT")},
        {('B'), QLatin1String("BACKUP")},
        {('B'), QLatin1String("BDB")},
        {('B'), QLatin1String("BEGIN")},
        {('B'), QLatin1String("BERKELEYDB")},
        {('B'), QLatin1String("BIGINT")},
        {('B'), QLatin1String("BINARY")},
        {('B'), QLatin1String("BIT")},
        {('B'), QLatin1String("BLOB")},
        {('B'), QLatin1String("BOOL")},
        {('B'), QLatin1String("BOOLEAN")},
        {('B'), QLatin1String("BREAK")},
        {('B'), QLatin1String("BROWSE")},
        {('B'), QLatin1String("BTREE")},
        {('B'), QLatin1String("BULK")},
        {('B'), QLatin1String("BY")},
        {('C'), QLatin1String("CALL")},
        {('C'), QLatin1String("CASCADED")},
        {('C'), QLatin1String("CASE")},
        {('C'), QLatin1String("CHAIN")},
        {('C'), QLatin1String("CHARACTER")},
        {('S'), QLatin1String("SET")},
        {('C'), QLatin1String("CHECKPOINT")},
        {('C'), QLatin1String("CLOSE")},
        {('C'), QLatin1String("CLUSTERED")},
        {('C'), QLatin1String("COALESCE")},
        {('C'), QLatin1String("COLLATE")},
        {('C'), QLatin1String("COLUMNS")},
        {('C'), QLatin1String("COMMENT")},
        {('C'), QLatin1String("COMMITTED")},
        {('C'), QLatin1String("COMPUTE")},
        {('C'), QLatin1String("CONNECT")},
        {('C'), QLatin1String("CONSISTENT")},
        {('C'), QLatin1String("CONSTRAINT")},
        {('C'), QLatin1String("CONTAINSTABLE")},
        {('C'), QLatin1String("CONTINUE")},
        {('C'), QLatin1String("CONVERT")},
        {('C'), QLatin1String("CREATE")},
        {('C'), QLatin1String("CROSS")},
        {('C'), QLatin1String("CURRENT_DATE")},
        {('_'), QLatin1String("_TIME")},
        {('_'), QLatin1String("_TIMESTAMP")},
        {('_'), QLatin1String("_USER")},
        {('C'), QLatin1String("CURSOR")},
        {('C'), QLatin1String("CYCLE")},
        {('D'), QLatin1String("DATABASES")},
        {('D'), QLatin1String("DATETIME")},
        {('D'), QLatin1String("DAY")},
        {('D'), QLatin1String("DBCC")},
        {('D'), QLatin1String("DEALLOCATE")},
        {('D'), QLatin1String("DEC")},
        {('D'), QLatin1String("DECIMAL")},
        {('D'), QLatin1String("DECLARE")},
        {('D'), QLatin1String("DEFAULT")},
        {('D'), QLatin1String("DEFINER")},
        {('D'), QLatin1String("DELAYED")},
        {('D'), QLatin1String("DELETE")},
        {('D'), QLatin1String("DELIMITERS")},
        {('D'), QLatin1String("DENY")},
        {('D'), QLatin1String("DESC")},
        {('D'), QLatin1String("DESCRIBE")},
        {('D'), QLatin1String("DETERMINISTIC")},
        {('D'), QLatin1String("DISABLE")},
        {('D'), QLatin1String("DISCARD")},
        {('D'), QLatin1String("DISK")},
        {('D'), QLatin1String("DISTINCT")},
        {('D'), QLatin1String("DISTINCTROW")},
        {('D'), QLatin1String("DISTRIBUTED")},
        {('D'), QLatin1String("DO")},
        {('D'), QLatin1String("DOUBLE")},
        {('D'), QLatin1String("DROP")},
        {('D'), QLatin1String("DUMMY")},
        {('D'), QLatin1String("DUMPFILE")},
        {('D'), QLatin1String("DUPLICATE")},
        {('E'), QLatin1String("ELSEIF")},
        {('E'), QLatin1String("ENABLE")},
        {('E'), QLatin1String("ENCLOSED")},
        {('E'), QLatin1String("END")},
        {('E'), QLatin1String("ENGINE")},
        {('E'), QLatin1String("ENUM")},
        {('E'), QLatin1String("ERRLVL")},
        {('E'), QLatin1String("ERRORS")},
        {('E'), QLatin1String("ESCAPED")},
        {('E'), QLatin1String("EXCEPT")},
        {('E'), QLatin1String("EXECUTE")},
        {('E'), QLatin1String("EXISTS")},
        {('E'), QLatin1String("EXIT")},
        {('E'), QLatin1String("EXPLAIN")},
        {('E'), QLatin1String("EXTENDED")},
        {('F'), QLatin1String("FETCH")},
        {('F'), QLatin1String("FIELDS")},
        {('F'), QLatin1String("FILE")},
        {('F'), QLatin1String("FILLFACTOR")},
        {('F'), QLatin1String("FIRST")},
        {('F'), QLatin1String("FIXED")},
        {('F'), QLatin1String("FLOAT")},
        {('F'), QLatin1String("FOLLOWING")},
        {('F'), QLatin1String("FOR")},
        {('E'), QLatin1String("EACH")},
        {('R'), QLatin1String("ROW")},
        {('F'), QLatin1String("FORCE")},
        {('F'), QLatin1String("FOREIGN")},
        {('F'), QLatin1String("FREETEXTTABLE")},
        {('F'), QLatin1String("FROM")},
        {('F'), QLatin1String("FULL")},
        {('F'), QLatin1String("FUNCTION")},
        {('G'), QLatin1String("GEOMETRYCOLLECTION")},
        {('G'), QLatin1String("GLOBAL")},
        {('G'), QLatin1String("GOTO")},
        {('G'), QLatin1String("GRANT")},
        {('G'), QLatin1String("GROUP")},
        {('H'), QLatin1String("HANDLER")},
        {('H'), QLatin1String("HASH")},
        {('H'), QLatin1String("HAVING")},
        {('H'), QLatin1String("HOLDLOCK")},
        {('H'), QLatin1String("HOUR")},
        {('I'), QLatin1String("IDENTITY_INSERT")},
        {('C'), QLatin1String("COL")},
        {('I'), QLatin1String("IF")},
        {('I'), QLatin1String("IGNORE")},
        {('I'), QLatin1String("IMPORT")},
        {('I'), QLatin1String("INDEX")},
        {('I'), QLatin1String("INFILE")},
        {('I'), QLatin1String("INNER")},
        {('I'), QLatin1String("INNODB")},
        {('I'), QLatin1String("INOUT")},
        {('I'), QLatin1String("INSERT")},
        {('I'), QLatin1String("INT")},
        {('I'), QLatin1String("INTEGER")},
        {('I'), QLatin1String("INTERSECT")},
        {('I'), QLatin1String("INTERVAL")},
        {('I'), QLatin1String("INTO")},
        {('I'), QLatin1String("INVOKER")},
        {('I'), QLatin1String("ISOLATION")},
        {('I'), QLatin1String("ITERATE")},
        {('J'), QLatin1String("JOIN")},
        {('K'), QLatin1String("KEYS")},
        {('K'), QLatin1String("KILL")},
        {('L'), QLatin1String("LANGUAGE")},
        {('L'), QLatin1String("LAST")},
        {('L'), QLatin1String("LEAVE")},
        {('L'), QLatin1String("LEFT")},
        {('L'), QLatin1String("LEVEL")},
        {('L'), QLatin1String("LIMIT")},
        {('L'), QLatin1String("LINENO")},
        {('L'), QLatin1String("LINES")},
        {('L'), QLatin1String("LINESTRING")},
        {('L'), QLatin1String("LOAD")},
        {('L'), QLatin1String("LOCAL")},
        {('L'), QLatin1String("LOCK")},
        {('L'), QLatin1String("LONGBLOB")},
        {('T'), QLatin1String("TEXT")},
        {('L'), QLatin1String("LOOP")},
        {('M'), QLatin1String("MATCHED")},
        {('M'), QLatin1String("MEDIUMBLOB")},
        {('I'), QLatin1String("INT")},
        {('T'), QLatin1String("TEXT")},
        {('M'), QLatin1String("MERGE")},
        {('M'), QLatin1String("MIDDLEINT")},
        {('M'), QLatin1String("MINUTE")},
        {('M'), QLatin1String("MODE")},
        {('M'), QLatin1String("MODIFIES")},
        {('M'), QLatin1String("MODIFY")},
        {('M'), QLatin1String("MONTH")},
        {('M'), QLatin1String("MULTILINESTRING")},
        {('P'), QLatin1String("POINT")},
        {('P'), QLatin1String("POLYGON")},
        {('N'), QLatin1String("NATIONAL")},
        {('N'), QLatin1String("NATURAL")},
        {('N'), QLatin1String("NCHAR")},
        {('N'), QLatin1String("NEXT")},
        {('N'), QLatin1String("NO")},
        {('N'), QLatin1String("NONCLUSTERED")},
        {('N'), QLatin1String("NULLIF")},
        {('N'), QLatin1String("NUMERIC")},
        {('O'), QLatin1String("OFF")},
        {('O'), QLatin1String("OFFSETS")},
        {('O'), QLatin1String("ON")},
        {('O'), QLatin1String("OPENDATASOURCE")},
        {('Q'), QLatin1String("QUERY")},
        {('R'), QLatin1String("ROWSET")},
        {('O'), QLatin1String("OPTIMIZE")},
        {('O'), QLatin1String("OPTIONALLY")},
        {('O'), QLatin1String("ORDER")},
        {('O'), QLatin1String("OUTER")},
        {('F'), QLatin1String("FILE")},
        {('O'), QLatin1String("OVER")},
        {('P'), QLatin1String("PARTIAL")},
        {('P'), QLatin1String("PARTITION")},
        {('P'), QLatin1String("PERCENT")},
        {('P'), QLatin1String("PIVOT")},
        {('P'), QLatin1String("PLAN")},
        {('P'), QLatin1String("POINT")},
        {('P'), QLatin1String("POLYGON")},
        {('P'), QLatin1String("PRECEDING")},
        {('P'), QLatin1String("PRECISION")},
        {('P'), QLatin1String("PREPARE")},
        {('P'), QLatin1String("PREV")},
        {('P'), QLatin1String("PRIMARY")},
        {('P'), QLatin1String("PRINT")},
        {('P'), QLatin1String("PRIVILEGES")},
        {('P'), QLatin1String("PROCEDURE")},
        {('P'), QLatin1String("PUBLIC")},
        {('P'), QLatin1String("PURGE")},
        {('Q'), QLatin1String("QUICK")},
        {('R'), QLatin1String("RAISERROR")},
        {('R'), QLatin1String("READS")},
        {('R'), QLatin1String("REAL")},
        {('R'), QLatin1String("RECONFIGURE")},
        {('R'), QLatin1String("REFERENCES")},
        {('R'), QLatin1String("RELEASE")},
        {('R'), QLatin1String("RENAME")},
        {('R'), QLatin1String("REPEATABLE")},
        {('R'), QLatin1String("REPLACE")},
        {('R'), QLatin1String("REPLICATION")},
        {('R'), QLatin1String("REQUIRE")},
        {('R'), QLatin1String("RESIGNAL")},
        {('R'), QLatin1String("RESTORE")},
        {('R'), QLatin1String("RESTRICT")},
        {('R'), QLatin1String("RETURNS")},
        {('R'), QLatin1String("REVOKE")},
        {('R'), QLatin1String("RIGHT")},
        {('R'), QLatin1String("ROLLBACK")},
        {('R'), QLatin1String("ROUTINE")},
        {('R'), QLatin1String("ROWCOUNT")},
        {('G'), QLatin1String("GUIDCOL")},
        {('R'), QLatin1String("RTREE")},
        {('R'), QLatin1String("RULE")},
        {('S'), QLatin1String("SAVEPOINT")},
        {('S'), QLatin1String("SCHEMA")},
        {('S'), QLatin1String("SECOND")},
        {('S'), QLatin1String("SELECT")},
        {('S'), QLatin1String("SERIALIZABLE")},
        {('S'), QLatin1String("SESSION_USER")},
        {('S'), QLatin1String("SETUSER")},
        {('S'), QLatin1String("SHARE")},
        {('S'), QLatin1String("SHOW")},
        {('S'), QLatin1String("SHUTDOWN")},
        {('S'), QLatin1String("SIMPLE")},
        {('S'), QLatin1String("SMALLINT")},
        {('S'), QLatin1String("SNAPSHOT")},
        {('S'), QLatin1String("SOME")},
        {('S'), QLatin1String("SONAME")},
        {('S'), QLatin1String("SQL")},
        {('S'), QLatin1String("STARTING")},
        {('S'), QLatin1String("STATISTICS")},
        {('S'), QLatin1String("STATUS")},
        {('S'), QLatin1String("STRIPED")},
        {('S'), QLatin1String("SYSTEM_USER")},
        {('T'), QLatin1String("TABLES")},
        {('T'), QLatin1String("TABLESPACE")},
        {('T'), QLatin1String("TEMPORARY")},
        {('T'), QLatin1String("TABLE")},
        {('T'), QLatin1String("TERMINATED")},
        {('T'), QLatin1String("TEXTSIZE")},
        {('T'), QLatin1String("THEN")},
        {('T'), QLatin1String("TIMESTAMP")},
        {('T'), QLatin1String("TINYBLOB")},
        {('I'), QLatin1String("INT")},
        {('T'), QLatin1String("TEXT")},
        {('T'), QLatin1String("TOP")},
        {('T'), QLatin1String("TRANSACTIONS")},
        {('T'), QLatin1String("TRIGGER")},
        {('T'), QLatin1String("TRUNCATE")},
        {('T'), QLatin1String("TSEQUAL")},
        {('T'), QLatin1String("TYPES")},
        {('U'), QLatin1String("UNBOUNDED")},
        {('U'), QLatin1String("UNCOMMITTED")},
        {('U'), QLatin1String("UNDEFINED")},
        {('U'), QLatin1String("UNION")},
        {('U'), QLatin1String("UNIQUE")},
        {('U'), QLatin1String("UNLOCK")},
        {('U'), QLatin1String("UNPIVOT")},
        {('U'), QLatin1String("UNSIGNED")},
        {('U'), QLatin1String("UPDATETEXT")},
        {('U'), QLatin1String("USAGE")},
        {('U'), QLatin1String("USE")},
        {('U'), QLatin1String("USER")},
        {('U'), QLatin1String("USING")},
        {('V'), QLatin1String("VALUES")},
        {('V'), QLatin1String("VARBINARY")},
        {('C'), QLatin1String("CHAR")},
        {('C'), QLatin1String("CHARACTER")},
        {('Y'), QLatin1String("YING")},
        {('V'), QLatin1String("VIEW")},
        {('W'), QLatin1String("WAITFOR")},
        {('W'), QLatin1String("WARNINGS")},
        {('W'), QLatin1String("WHEN")},
        {('W'), QLatin1String("WHERE")},
        {('W'), QLatin1String("WHILE")},
        {('W'), QLatin1String("WITH")},
        {('R'), QLatin1String("ROLLUP")},
        {('I'), QLatin1String("IN")},
        {('W'), QLatin1String("WORK")},
        {('W'), QLatin1String("WRITETEXT")},
        {('Y'), QLatin1String("YEAR")}
    };

    sql_types = {

    };

    sql_literals = {
                    {('A'), QLatin1String("TRUE")},
                    {('F'), QLatin1String("FALSE")},
                    {('N'), QLatin1String("NULL")},
                    };

    sql_builtin = {
        {('A'), QLatin1String("AVG")},
        {('C'), QLatin1String("COUNT")},
        {('F'), QLatin1String("FIRST")},
        {('F'), QLatin1String("FORMAT")},
        {('L'), QLatin1String("LAST")},
        {('L'), QLatin1String("LCASE")},
        {('L'), QLatin1String("LEN")},
        {('M'), QLatin1String("MAX")},
        {('M'), QLatin1String("MID")},
        {('M'), QLatin1String("MIN")},
        {('M'), QLatin1String("MOD")},
        {('N'), QLatin1String("NOW")},
        {('R'), QLatin1String("ROUND")},
        {('S'), QLatin1String("SUM")},
        {('U'), QLatin1String("UCASE")}
    };

    sql_other = {

    };
}
void loadSQLData(LanguageData &types,
                 LanguageData &keywords,
                 LanguageData &builtin,
                 LanguageData &literals,
                 LanguageData &other) {
    if (!sqlDataInitialized) {
        initSQLData();
        sqlDataInitialized = true;
    }
    types = sql_types;
    keywords = sql_keywords;
    builtin = sql_builtin;
    literals = sql_literals;
    other = sql_other;
}

/********************************************************/
/***   JSON DATA      ***********************************/
/********************************************************/
static bool jsonDataInitialized = false;
static LanguageData json_keywords;
static LanguageData json_types;
static LanguageData json_literals;
static LanguageData json_builtin;
static LanguageData json_other;
void initJSONData() {
    json_keywords = {
    };

    json_types = {
    };

    json_literals = {
        {('f'), QLatin1String("false")},
        {('t'), QLatin1String("true")},
        {('n'), QLatin1String("null")}
    };

    json_builtin = {
    };

    json_other = {
    };
}
void loadJSONData(LanguageData &types,
                  LanguageData &keywords,
                  LanguageData &builtin,
                  LanguageData &literals,
                  LanguageData &other) {
    if (!jsonDataInitialized) {
        initJSONData();
        jsonDataInitialized = true;
    }
    types = json_types;
    keywords = json_keywords;
    builtin = json_builtin;
    literals = json_literals;
    other = json_other;
}

/********************************************************/
/***   YAML DATA  ***************************************/
/********************************************************/
static bool YAMLDataInitialized = false;
static LanguageData YAML_keywords;
static LanguageData YAML_types;
static LanguageData YAML_literals;
static LanguageData YAML_builtin;
static LanguageData YAML_other;
void initYAMLData() {
    YAML_keywords = {};
    YAML_types = {};
    YAML_literals = {
                     {('f'), QLatin1String("false")},
                     {('t'), QLatin1String("true")},
                     {('n'), QLatin1String("null")},
                     };

    YAML_builtin = {};
    YAML_other = {};
}
void loadYAMLData(LanguageData &types,
                  LanguageData &keywords,
                  LanguageData &builtin,
                  LanguageData &literals,
                  LanguageData &other) {
    if (!YAMLDataInitialized) {
        initYAMLData();
        YAMLDataInitialized = true;
    }
    types = YAML_types;
    keywords = YAML_keywords;
    builtin = YAML_builtin;
    literals = YAML_literals;
    other = YAML_other;
}




} // namespace code
} // namespace qx
