//
// Created by wenoysd on 01/06/2026.
//

#include "Utilities.h"
#include <iostream>


char* Utilities::getCharInput()
{
    char* temp = new char[65];
    std::cin >> temp;
    return temp;
}


Utilities::Utilities()
{
    nightPrompt =  "Levando em consideração o usuário como sendo uma pessoa com deficiência visuais, diga o grau de iluminação do ambiente explique de forma clara o que está sendo descrito na imagem a seguir";

    shortPrompt =  "Levando em consideração o usuário como sendo uma pessoa com deficiência visuais, verifique o objeto de destaque da image, caso haja algo escrito, diga o que está escrito, depois, diga o estado em que o objeto se encontra, em condições normais ou etc";

    landscapePrompt =  "Levando em consideração o usuário como sendo uma pessoa com deficiência visuais, diga o que é a paisagem a seguir, com lugares de destaque, e se possível, diga o que está ocorrendo";

}


String Utilities::extractCleanText(String rawPayload)
{
    // 1. Find the exact start of the text value
    int textStart = rawPayload.indexOf("\"text\": \"");
    if (textStart == -1) return "Error: Could not find text block.";

    textStart += 9; // Move the index past "text": " to the actual first letter

    // 2. Find where the thought signature starts
    int thoughtStart = rawPayload.indexOf("\"thoughtSignature\"");

    int textEnd;
    if (thoughtStart != -1) {
        // Find the closing quote and comma (",) right before thoughtSignature
        textEnd = rawPayload.lastIndexOf("\",", thoughtStart);
    } else {
        // Failsafe just in case thoughtSignature isn't in a future response
        textEnd = rawPayload.indexOf("\",\n", textStart);
    }

    // 3. Extract exactly what is between those two points
    if (textEnd == -1 || textEnd <= textStart) return "Error: Parsing failed.";

    String cleanText = rawPayload.substring(textStart, textEnd);

    // 4. The API sends newlines as literal '\' and 'n'. We translate them back to real newlines.
    cleanText.replace("\\n", "\n");
    // The API escapes quotes inside the text. Translate them back.
    cleanText.replace("\\\"", "\"");

    return cleanText;
};
