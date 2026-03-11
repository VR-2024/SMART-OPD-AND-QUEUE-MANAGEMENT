#ifndef TOKEN_H
#define TOKEN_H

class Token {
private:
    static int currentTokenNumber;
    int tokenNumber;

public:
    // Constructor
    Token();
    
    // Destructor
    ~Token();

    // Generate a new token
    int generateToken();

    // Get current token number
    int getTokenNumber() const;

    // Reset token counter (useful for new day)
    static void resetTokenCounter();

    // Get the next token without consuming it
    static int getNextTokenNumber();
};

#endif // TOKEN_H
