#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <algorithm>

using namespace std;

// Remove leading zeros (leave one if all zeros)
string stripLeadingZeros(const string &s) {
    string res = s;
    int i = 0;
    while (i + 1 < (int)res.size() && res[i] == '0') i++;
    return res.substr(i);
}

// Remove trailing zeros (for fractional part)
string stripTrailingZeros(const string &s) {
    string res = s;
    while (!res.empty() && res.back() == '0') res.pop_back();
    return res;
}

// Check if valid double format
bool isValidDouble(const string &s) {
    if (s.empty()) return false;
    int i = 0;
    if (s[i] == '+' || s[i] == '-') i++;
    if (i == (int)s.size()) return false;

    bool hasDot = false, beforeDot = false, afterDot = false;

    for (; i < (int)s.size(); i++) {
        if (isdigit(s[i])) {
            if (!hasDot) beforeDot = true;
            else afterDot = true;
        } else if (s[i] == '.') {
            if (hasDot) return false;
            hasDot = true;
        } else {
            return false;
        }
    }

    if (hasDot && (!beforeDot || !afterDot)) return false;
    if (!beforeDot && !hasDot) return false;
    return true;
}

// Split number into sign, integer part, and fractional part
void splitNumber(const string &s, string &sign, string &intPart, string &fracPart) {
    sign = "+";
    int i = 0;
    if (s[i] == '+' || s[i] == '-') {
        sign = string(1, s[i]);
        i++;
    }

    string num = s.substr(i);
    size_t dotPos = num.find('.');
    if (dotPos == string::npos) {
        intPart = stripLeadingZeros(num);
        fracPart = "";
    } else {
        intPart = stripLeadingZeros(num.substr(0, dotPos));
        fracPart = num.substr(dotPos + 1);
        fracPart = stripTrailingZeros(fracPart);
    }

    if (intPart.empty()) intPart = "0";
}

// Helper: add positive integers as strings
string addStrings(const string &a, const string &b) {
    string res = "";
    int carry = 0, i = a.size() - 1, j = b.size() - 1;
    while (i >= 0 || j >= 0 || carry) {
        int sum = carry;
        if (i >= 0) sum += a[i--] - '0';
        if (j >= 0) sum += b[j--] - '0';
        res.push_back((sum % 10) + '0');
        carry = sum / 10;
    }
    reverse(res.begin(), res.end());
    return res;
}

// Helper: subtract positive integers a - b (assume a >= b)
string subtractStrings(const string &a, const string &b) {
    string res = "";
    int borrow = 0, i = a.size() - 1, j = b.size() - 1;
    while (i >= 0) {
        int diff = (a[i] - '0') - borrow;
        if (j >= 0) diff -= (b[j--] - '0');
        if (diff < 0) {
            diff += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }
        res.push_back(diff + '0');
        i--;
    }
    reverse(res.begin(), res.end());
    return stripLeadingZeros(res);
}

// Pad strings for alignment (right-pad for fraction, left-pad for integer)
void padStrings(string &a, string &b, bool padRight) {
    if (padRight) {
        while (a.size() < b.size()) a.push_back('0');
        while (b.size() < a.size()) b.push_back('0');
    } else {
        while (a.size() < b.size()) a.insert(a.begin(), '0');
        while (b.size() < a.size()) b.insert(b.begin(), '0');
    }
}

// Add positive doubles (as strings)
string addPositiveDoubles(const string &a, const string &b) {
    string intA, fracA, intB, fracB, dummy;
    splitNumber(a, dummy, intA, fracA);
    splitNumber(b, dummy, intB, fracB);

    padStrings(fracA, fracB, true); // align fractional
    padStrings(intA, intB, false);  // align integer

    // Add fractions
    string fracSum = addStrings(fracA, fracB);
    string intSum = addStrings(intA, intB);

    // Handle fractional carry
    if (fracSum.size() > fracA.size()) {
        string carry = fracSum.substr(0, fracSum.size() - fracA.size());
        fracSum = fracSum.substr(fracSum.size() - fracA.size());
        intSum = addStrings(intSum, carry);
    }

    fracSum = stripTrailingZeros(fracSum);
    if (!fracSum.empty())
        return intSum + "." + fracSum;
    else
        return intSum;
}

// Compare positive doubles (returns 1 if a > b, 0 if equal, -1 if a < b)
int comparePositiveDoubles(const string &a, const string &b) {
    string intA, fracA, intB, fracB, dummy;
    splitNumber(a, dummy, intA, fracA);
    splitNumber(b, dummy, intB, fracB);

    if (intA.size() != intB.size()) return (intA.size() > intB.size() ? 1 : -1);
    if (intA != intB) return (intA > intB ? 1 : -1);

    padStrings(fracA, fracB, true);
    if (fracA != fracB) return (fracA > fracB ? 1 : -1);
    return 0;
}

// Subtract positive doubles a - b (assume a >= b)
string subtractPositiveDoubles(const string &a, const string &b) {
    if (comparePositiveDoubles(a, b) < 0) {
        string res = subtractPositiveDoubles(b, a);
        return "-" + res;
    }

    string intA, fracA, intB, fracB, dummy;
    splitNumber(a, dummy, intA, fracA);
    splitNumber(b, dummy, intB, fracB);

    padStrings(fracA, fracB, true);
    padStrings(intA, intB, false);

    string fracRes = "";
    string intRes = intA;

    // Subtract fractional part with borrow
    int borrow = 0;
    for (int i = fracA.size() - 1; i >= 0; i--) {
        int diff = (fracA[i] - '0') - (fracB[i] - '0') - borrow;
        if (diff < 0) {
            diff += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }
        fracRes.push_back(diff + '0');
    }
    reverse(fracRes.begin(), fracRes.end());
    fracRes = stripTrailingZeros(fracRes);

    // Subtract integer part with borrow
    int i = intRes.size() - 1;
    int j = intB.size() - 1;
    string intResFinal = "";
    while (i >= 0) {
        int diff = (intRes[i] - '0') - borrow;
        if (j >= 0) diff -= (intB[j--] - '0');
        if (diff < 0) {
            diff += 10;
            borrow = 1;
        } else borrow = 0;
        intResFinal.push_back(diff + '0');
        i--;
    }
    reverse(intResFinal.begin(), intResFinal.end());
    intResFinal = stripLeadingZeros(intResFinal);
    if (intResFinal.empty()) intResFinal = "0";

    if (!fracRes.empty())
        return intResFinal + "." + fracRes;
    else
        return intResFinal;
}

// Wrapper: handle signs
string addDoubles(const string &a, const string &b) {
    string signA, signB, dummy, dummy2, dummy3;
    splitNumber(a, signA, dummy, dummy2);
    splitNumber(b, signB, dummy, dummy3);

    if (signA == "+" && signB == "+") return addPositiveDoubles(a, b);
    if (signA == "-" && signB == "-") return "-" + addPositiveDoubles(a.substr(1), b.substr(1));
    if (signA == "+" && signB == "-") return subtractPositiveDoubles(a, b.substr(1));
    if (signA == "-" && signB == "+") return subtractPositiveDoubles(b, a.substr(1));
    return "0";
}

int main() {
    string filename;
    cout << "Enter input filename: ";
    cin >> filename;

    ifstream fin(filename);
    if (!fin.is_open()) {
        cerr << "Error: Cannot open file.\n";
        return 1;
    }

    string line;
    while (getline(fin, line)) {
        if (line.empty()) continue;
        istringstream iss(line);
        string a, b;
        if (!(iss >> a >> b)) continue;

        if (!isValidDouble(a)) {
            cout << "Invalid number: " << a << endl;
            continue;
        }
        if (!isValidDouble(b)) {
            cout << "Invalid number: " << b << endl;
            continue;
        }

        string result = addDoubles(a, b);
        cout << a << " + " << b << " = " << result << endl;
    }
    fin.close();
    return 0;
}
