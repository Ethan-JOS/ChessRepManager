#pragma once
#include <exception>
#include <string>

class ChessRepException : public std::exception {
	std::string info;
protected:
	explicit ChessRepException(const std::string& i) : info(i) {}
public:
	const char* what() const noexcept override { return info.c_str(); }
};

//COUPS
class CoupException : public ChessRepException {
protected:
	explicit CoupException(const std::string& i) : ChessRepException(i) {}
};

class CoupFormatException : public CoupException {
public:
	explicit CoupFormatException(const std::string& i) : CoupException("Erreur de format : " + i) {}
};

class CoupImpossibleException : public CoupException {
public:
	explicit CoupImpossibleException(const std::string& i) : CoupException("Coup impossible : " + i) {}
};

//REPERTOIRE
class RepertoireException : public ChessRepException {
protected:
	explicit RepertoireException(const std::string& i) : ChessRepException(i) {}
};

class RepertoireAbsentException : public RepertoireException {
public:
	RepertoireAbsentException() : RepertoireException("Aucun répertoire sélectionné") {}
};

class RacineException : public RepertoireException {
public:
	RacineException() : RepertoireException("Vous êtes à la racine") {}
};

class IndiceHorsRepertoireException : public RepertoireException {
public:
	explicit IndiceHorsRepertoireException() : RepertoireException("L'indice rentré est invalide") {}
};

class CoupHorsRepertoireException : public RepertoireException {
public:
	explicit CoupHorsRepertoireException() : RepertoireException("Coup incorrect") {}
};

//FICHIERS
class FichierException : public ChessRepException {
protected:
	explicit FichierException(const std::string& i) : ChessRepException(i) {}
};

class FichierOuvertureException : public FichierException {
public:
	explicit FichierOuvertureException(const std::string& nom) : FichierException("Impossible d'ouvrir le fichier " + nom) {}
};

class FichierFormatException : public FichierException {
public:
	explicit FichierFormatException(const std::string& i) : FichierException("Fichier illisible : " + i) {}
};

//LICHESS
class LichessException : public ChessRepException {
protected:
	explicit LichessException(const std::string& i) : ChessRepException("Lichess : " + i) {}
};

class LichessConnexionException : public LichessException {
public:
	explicit LichessConnexionException(const std::string& i) : LichessException(i) {}
};

class LichessTokenException : public LichessException {
public:
	LichessTokenException() : LichessException("variable d'environnement LICHESS_TOKEN absente") {}
};

class LichessPositionException : public LichessException {
public:
	explicit LichessPositionException(const std::string& i) : LichessException(i) {}
};

// APPLICATION
class CommandeException : public ChessRepException {
public:
	explicit CommandeException() : ChessRepException("Commande entrée invalide") {}
};