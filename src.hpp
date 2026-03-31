#pragma once //include guard

#undef strtok

namespace sjtu {

char *strtok(char * __restrict str, const char * __restrict delim);


char *strtok(char * __restrict str, const char * __restrict delim) {
	// Static variable to remember position for next call
	static char *next_token = nullptr;

	// If str is provided, start from str; otherwise continue from saved position
	char *current = (str != nullptr) ? str : next_token;

	// If current is null, return null
	if (current == nullptr) {
		return nullptr;
	}

	// Skip leading delimiters
	while (*current != '\0') {
		bool is_delim = false;
		const char *d = delim;
		while (*d != '\0') {
			if (*current == *d) {
				is_delim = true;
				break;
			}
			d++;
		}
		if (!is_delim) {
			break;
		}
		current++;
	}

	// If we reached end of string, no more tokens
	if (*current == '\0') {
		next_token = nullptr;
		return nullptr;
	}

	// Mark the start of the token
	char *token_start = current;

	// Find the next delimiter
	while (*current != '\0') {
		const char *d = delim;
		while (*d != '\0') {
			if (*current == *d) {
				// Found a delimiter, replace it with '\0'
				*current = '\0';
				next_token = current + 1;
				return token_start;
			}
			d++;
		}
		current++;
	}

	// Reached end of string without finding a delimiter
	next_token = nullptr;
	return token_start;
}

} // namespace sjtu

