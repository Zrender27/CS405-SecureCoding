// Encryption.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <cassert>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

/// <summary>
/// Encrypt or decrypt a source string using XOR and the provided key.
/// </summary>
/// <param name="source">input string to process</param>
/// <param name="key">key to use in encryption / decryption</param>
/// <returns>transformed string</returns>
std::string encrypt_decrypt(const std::string& source, const std::string& key)
{
  // Store lengths before the loop to avoid recalculating them for every character.
  const auto key_length = key.length();
  const auto source_length = source.length();

  // Validate that both values contain data before processing.
  assert(key_length > 0);
  assert(source_length > 0);

  std::string output = source;

  // Loop through the source string character by character.
  for (size_t i = 0; i < source_length; ++i)
  {
    // XOR each source character with a character from the key. The modulo operator
    // lets the key repeat when the source string is longer than the key.
    output[i] = source[i] ^ key[i % key_length];
  }

  // The encrypted/decrypted output must stay the same length as the source.
  assert(output.length() == source_length);

  return output;
}

std::string read_file(const std::string& filename)
{
  // Open in binary mode so newline and encrypted byte values are preserved exactly.
  std::ifstream input_file(filename, std::ios::binary);

  if (!input_file)
  {
    throw std::runtime_error("Unable to open input file: " + filename);
  }

  std::ostringstream buffer;
  buffer << input_file.rdbuf();

  return buffer.str();
}

std::string get_student_name(const std::string& string_data)
{
  std::string student_name;

  // Find the first newline.
  size_t pos = string_data.find('\n');
  if (pos != std::string::npos)
  {
    // Copy everything before the first newline as the student name.
    student_name = string_data.substr(0, pos);

    // Remove a carriage return if the file was created with Windows line endings.
    if (!student_name.empty() && student_name.back() == '\r')
    {
      student_name.pop_back();
    }
  }

  return student_name;
}

std::string get_current_date()
{
  std::time_t current_time = std::time(nullptr);
  std::tm local_time{};

#ifdef _WIN32
  localtime_s(&local_time, &current_time);
#else
  localtime_r(&current_time, &local_time);
#endif

  std::ostringstream date_stream;
  date_stream << std::put_time(&local_time, "%Y-%m-%d");
  return date_stream.str();
}

void save_data_file(const std::string& filename, const std::string& student_name, const std::string& key, const std::string& data)
{
  // Open in binary mode so encrypted data is saved without character conversion.
  std::ofstream output_file(filename, std::ios::binary);

  if (!output_file)
  {
    throw std::runtime_error("Unable to save output file: " + filename);
  }

  // Required file format:
  // Line 1: student name
  // Line 2: timestamp (yyyy-mm-dd)
  // Line 3: key used
  // Line 4+: data
  output_file << student_name << '\n';
  output_file << get_current_date() << '\n';
  output_file << key << '\n';
  output_file << data;
}

int main()
{
  try
  {
    std::cout << "Encryption Decryption Test!" << std::endl;

    // Input file format:
    // Line 1: <student name>
    // Line 2: <Lorem Ipsum Generator website used>
    // Lines 3+: <lorem ipsum generated with 3 paragraphs>
    const std::string file_name = "inputdatafile.txt";
    const std::string encrypted_file_name = "encrypteddatafile.txt";
    const std::string decrypted_file_name = "decrytpteddatafile.txt";
    const std::string key = "password";

    const std::string source_string = read_file(file_name);

    // Get the student name from the data file.
    const std::string student_name = get_student_name(source_string);

    // Encrypt the source string with the key.
    const std::string encrypted_string = encrypt_decrypt(source_string, key);

    // Save encrypted_string to file.
    save_data_file(encrypted_file_name, student_name, key, encrypted_string);

    // Decrypt encrypted_string with the same key.
    const std::string decrypted_string = encrypt_decrypt(encrypted_string, key);

    // Save decrypted_string to file.
    save_data_file(decrypted_file_name, student_name, key, decrypted_string);

    std::cout << "Read File: " << file_name
              << " - Encrypted To: " << encrypted_file_name
              << " - Decrypted To: " << decrypted_file_name << std::endl;
  }
  catch (const std::exception& ex)
  {
    std::cerr << "Error: " << ex.what() << std::endl;
    return 1;
  }

  return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu
