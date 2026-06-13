#include <iostream>
#include <tuple>
#include <vector>
#include <cmath>

void RSA(int e, int n, int m, int C[]);

void RSA(int e, int n, int m, std::vector<int> C);

std::pair<int, int> primeTrialDivision(int n);

int gcd(int a, int b);

std::pair<int, int> computeLinCombo(int a, int m);

int modExp(int C, int d, int n);

bool isEven(int x);

int main()
{
	int e = 7;

	std::cout << "e: " << e << std::endl;

	int n = 4453;

	std::cout << "n: " << n << std::endl;

	std::vector<int> ciphertext = { 1400, 2218, 99, 2088, 4191, 84, 843, 99, 4191, 3780, 764, 4191, 2979, 2269, 99, 764,
	2218, 2269, 2088, 843, 3015, 99, 2970, 1443, 1655, 99, 3237, 2979, 99, 447, 1443, 3237,
	1032, 2382, 871, 843, 1655, 99, 871, 1443, 99, 4242, 843, 99, 4191, 2269, 99, 843,
	4191, 2269, 2979, 99, 871, 1443, 99, 2382, 2269, 843, 99, 4191, 2269, 99, 3237, 2979,
	99, 871, 843, 3780, 843, 1032, 2088, 1443, 2962, 843, 2916, 99, 3237, 2979, 99, 764,
	2218, 2269, 2088, 99, 2088, 4191, 2269, 99, 447, 1443, 3237, 843, 99, 871, 1655, 2382,
	843, 99, 4242, 843, 447, 4191, 2382, 2269, 843, 99, 2218, 99, 447, 4191, 2962, 99,
	2962, 1443, 99, 3780, 1443, 2962, 1294, 843, 1655, 99, 2970, 2218, 1294, 2382, 1655, 843,
	99, 1443, 2382, 871, 99, 2088, 1443, 764, 99, 871, 1443, 99, 2382, 2269, 843, 99,
	3237, 2979, 99, 871, 843, 3780, 843, 1032, 2088, 1443, 2962, 843, 2916, 1400,
	};

	int m = ciphertext.size();

	std::cout << "m: " << m << std::endl;

	std::cout << "Ciphertext: " << std::endl;

	for (int num : ciphertext)
	{
		std::cout << num << " ";
	}

	std::cout << std::endl << std::endl;

	RSA(e, n, m, ciphertext);

	return 0;
}

void RSA(int e, int n, int m, int C[])
{
	std::pair<int, int> nFactors = primeTrialDivision(n);

	if (nFactors.first == -1 && nFactors.second == -1)
	{
		std::cout << "Public key is not valid!";
		return;
	}

	int p = nFactors.first;
	int q = nFactors.second;
	int phi = (p - 1) * (q - 1);

	if (gcd(phi, e) != 1)
	{
		std::cout << "Public key is not valid!";
		return;
	}






	std::pair<int, int> coeffs = computeLinCombo(e, phi);

	int d = coeffs.first;

	std::cout << "p: " << p << std::endl << "q: " << q << std::endl << "phi: " << phi << std::endl << "d: " << d << std::endl;

	std::vector<int> decryptedInts;

	std::cout << "Decrypted integers: " << std::endl;

	for (int i = 0; i < m; ++i)
	{
		decryptedInts.push_back(modExp(C[i], d, n));
		std::cout << decryptedInts[i] << " ";
	}






	std::cout << std::endl << std::endl;

	std::cout << "The original text is encoded as follows: A is 7, B is 8, ..., Z is 32, a blank is 33, quotation marks: 34, a comma: 35, a period : 36, an apostrophe : 37" << std::endl;
	std::cout << "Decrypted text: " << std::endl << std::endl;

	for (int chars : decryptedInts)
	{
		if (chars >= 7 && chars <= 32)
		{
			std::cout << static_cast<char>(chars + 58);
		}

		switch (chars)
		{
		case 33:
			std::cout << " ";
			break;
		case 34:
			std::cout << '"';
			break;
		case 35:
			std::cout << ",";
			break;
		case 36:
			std::cout << ".";
			break;
		case 37:
			std::cout << "'";
			break;
		default:
			break;
		}
	}
}

void RSA(int e, int n, int m, std::vector<int> C)
{
	RSA(e, n, m, &C[0]);
}

std::pair<int, int> primeTrialDivision(int n)
{
	std::vector<int> nFactors;

	for (int p = 2; p <= std::sqrt(n); p++)
	{
		if (n % p != 0)
		{
			continue;
		}

		for (int j = 2; j <= std::sqrt(p); j++)
		{
			if (p % j == 0)
			{
				return { -1, -1 };
			}
		}

		int q = n / p;

		for (int j = 2; j <= std::sqrt(q); j++)
		{
			if (q % j == 0)
			{
				return { -1, -1 };
			}
		}

		nFactors.push_back(p);
		nFactors.push_back(q);
	}

	if (nFactors.size() != 2)
		return { -1, -1 };
	else
		return std::pair<int, int>(nFactors[0], nFactors[1]);
}

int gcd(int a, int b)
{
	int r = a % b;

	return r == 0 ? b : gcd(b, r);
}

std::pair<int, int> computeLinCombo(int a, int m)
{
	int alpha = 1;
	int beta = 1;

	int currentA = a;
	int currentM = m;

	while (currentA - currentM != 1)
	{
		if (a * alpha > m * beta)
		{
			++beta;
			currentM = m * beta;
		}

		++alpha;
		currentA = a * alpha;
	}

	return { alpha, -beta };
}

int modExp(int C, int d, int n)
{
	std::vector<int> multipliedInts;

	int rem = 1;

	while (d >= 1)
	{
		if (isEven(d))
		{
			d = d / 2;
			C = (C * C) % n;
		}
		else
		{
			multipliedInts.push_back(C);
			--d;
		}
	}

	for (int nums : multipliedInts)
	{
		rem *= nums;
		if (rem >= n)
			rem = rem % n;
	}

	return rem;
}

bool isEven(int x)
{
	return (x % 2) == 0;
}