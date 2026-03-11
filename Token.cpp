#include "Token.h"

// Initialize static member variable
int Token::currentTokenNumber = 0;

// Default Constructor
Token::Token() : tokenNumber(0) {
}

// Destructor
Token::~Token() {
}

// Generate a new token and return it
int Token::generateToken() {
    currentTokenNumber++;
    tokenNumber = currentTokenNumber;
    return tokenNumber;
}

// Get current token number
int Token::getTokenNumber() const {
    return tokenNumber;
}

// Reset token counter (useful for new day)
void Token::resetTokenCounter() {
    currentTokenNumber = 0;
}

// Get the next token without consuming it
int Token::getNextTokenNumber() {
    return currentTokenNumber + 1;
}
