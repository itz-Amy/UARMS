#pragma once
using namespace System;
using namespace System::Security::Cryptography;
using namespace System::Text;

public ref class PasswordHasher abstract sealed {
public:
	static String^ HashPassword(String^ password) {
		SHA256^ sha = SHA256::Create();
		array<Byte>^ bytes = sha->ComputeHash(Encoding::UTF8->GetBytes(password));
		return BitConverter::ToString(bytes)->Replace("-", "")->ToLower();
	}
};