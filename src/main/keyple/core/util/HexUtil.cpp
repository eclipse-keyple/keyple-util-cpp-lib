/******************************************************************************
 * Copyright (c) 2025 Calypso Networks Association https://calypsonet.org/    *
 *                                                                            *
 * See the NOTICE file(s) distributed with this work for additional           *
 * information regarding copyright ownership.                                 *
 *                                                                            *
 * This program and the accompanying materials are made available under the   *
 * terms of the Eclipse Public License 2.0 which is available at              *
 * http://www.eclipse.org/legal/epl-2.0                                       *
 *                                                                            *
 * SPDX-License-Identifier: EPL-2.0                                           *
 ******************************************************************************/

#include "keyple/core/util/HexUtil.hpp"

#include <sstream>
#include <string>
#include <vector>

#include "keyple/core/util/cpp/exception/StringIndexOutOfBoundsException.hpp"

namespace keyple {
namespace core {
namespace util {

using keyple::core::util::cpp::exception::StringIndexOutOfBoundsException;

/*
 * Function-local statics: built on first use, so that HexUtil can safely be
 * called from the static initializers of other translation units.
 */
static const std::vector<std::string>&
byteToHex()
{
    static const std::vector<std::string> table = {
        "00", "01", "02", "03", "04", "05", "06", "07", "08", "09", "0A", "0B",
        "0C", "0D", "0E", "0F", "10", "11", "12", "13", "14", "15", "16", "17",
        "18", "19", "1A", "1B", "1C", "1D", "1E", "1F", "20", "21", "22", "23",
        "24", "25", "26", "27", "28", "29", "2A", "2B", "2C", "2D", "2E", "2F",
        "30", "31", "32", "33", "34", "35", "36", "37", "38", "39", "3A", "3B",
        "3C", "3D", "3E", "3F", "40", "41", "42", "43", "44", "45", "46", "47",
        "48", "49", "4A", "4B", "4C", "4D", "4E", "4F", "50", "51", "52", "53",
        "54", "55", "56", "57", "58", "59", "5A", "5B", "5C", "5D", "5E", "5F",
        "60", "61", "62", "63", "64", "65", "66", "67", "68", "69", "6A", "6B",
        "6C", "6D", "6E", "6F", "70", "71", "72", "73", "74", "75", "76", "77",
        "78", "79", "7A", "7B", "7C", "7D", "7E", "7F", "80", "81", "82", "83",
        "84", "85", "86", "87", "88", "89", "8A", "8B", "8C", "8D", "8E", "8F",
        "90", "91", "92", "93", "94", "95", "96", "97", "98", "99", "9A", "9B",
        "9C", "9D", "9E", "9F", "A0", "A1", "A2", "A3", "A4", "A5", "A6", "A7",
        "A8", "A9", "AA", "AB", "AC", "AD", "AE", "AF", "B0", "B1", "B2", "B3",
        "B4", "B5", "B6", "B7", "B8", "B9", "BA", "BB", "BC", "BD", "BE", "BF",
        "C0", "C1", "C2", "C3", "C4", "C5", "C6", "C7", "C8", "C9", "CA", "CB",
        "CC", "CD", "CE", "CF", "D0", "D1", "D2", "D3", "D4", "D5", "D6", "D7",
        "D8", "D9", "DA", "DB", "DC", "DD", "DE", "DF", "E0", "E1", "E2", "E3",
        "E4", "E5", "E6", "E7", "E8", "E9", "EA", "EB", "EC", "ED", "EE", "EF",
        "F0", "F1", "F2", "F3", "F4", "F5", "F6", "F7", "F8", "F9", "FA", "FB",
        "FC", "FD", "FE", "FF"};

    return table;
}

static const std::vector<std::uint8_t>&
hexToNibble()
{
    static const std::vector<std::uint8_t> table = {
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF,
    };

    return table;
}

HexUtil::HexUtil()
{
}

bool
HexUtil::isValid(const std::string& hex)
{
    if (hex.length() == 0 || hex.length() % 2 != 0) {
        return false;
    }

    for (int i = 0; i < static_cast<int>(hex.size()); i++) {
        if (hexToNibble()[static_cast<std::uint8_t>(hex.at(i))] == 0xFF) {
            return false;
        }
    }

    return true;
}

const std::vector<std::uint8_t>
HexUtil::toByteArray(const std::string& hex)
{
    std::vector<std::uint8_t> tab(hex.size() / 2);

    if (hex.length() % 2) {
        throw StringIndexOutOfBoundsException("string has odd length");
    }

    for (int i = 0; i < static_cast<int>(hex.length()); i += 2) {
        tab[i / 2]
            = ((hexToNibble()[static_cast<std::uint8_t>(hex.at(i))] << 4)
               + (hexToNibble()[static_cast<std::uint8_t>(hex.at(i + 1))]
                  & 0xFF));
    }

    return tab;
}

uint8_t
HexUtil::toByte(const std::string& hex)
{
    uint8_t val = 0;

    for (int i = 0; i < static_cast<int>(hex.length()); i++) {
        val <<= 4;
        val |= (hexToNibble()[static_cast<std::uint8_t>(hex.at(i))] & 0xFF);
    }

    return val;
}

uint16_t
HexUtil::toShort(const std::string& hex)
{
    uint16_t val = 0;

    for (int i = 0; i < static_cast<int>(hex.length()); i++) {
        val <<= 4;
        val |= (hexToNibble()[static_cast<std::uint8_t>(hex.at(i))] & 0xFF);
    }

    return val;
}

uint32_t
HexUtil::toInt(const std::string& hex)
{
    uint32_t val = 0;

    for (int i = 0; i < static_cast<int>(hex.length()); i++) {
        val <<= 4;
        val |= (hexToNibble()[static_cast<std::uint8_t>(hex.at(i))] & 0xFF);
    }

    return val;
}

uint64_t
HexUtil::toLong(const std::string& hex)
{
    uint64_t val = 0;

    for (int i = 0; i < static_cast<int>(hex.length()); i++) {
        val <<= 4;
        val |= (hexToNibble()[static_cast<std::uint8_t>(hex.at(i))] & 0xFF);
    }

    return val;
}

const std::string
HexUtil::toHex(const std::vector<std::uint8_t>& tab)
{
    std::stringstream ss;

    for (const auto& b : tab) {
        ss << (byteToHex()[b & 0xFF]);
    }

    return ss.str();
}

const std::string
HexUtil::toHex(const std::uint8_t val)
{
    return byteToHex()[val & 0xFF];
}

const std::string
HexUtil::toHex(const std::uint16_t val)
{
    if ((val & 0xFF00) == 0) {
        return byteToHex()[val & 0xFF];
    }

    return byteToHex()[val >> 8 & 0xFF] + byteToHex()[val & 0xFF];
}

const std::string
HexUtil::toHex(const std::uint32_t val)
{
    if ((val & 0xFFFFFF00) == 0) {
        return byteToHex()[val & 0xFF];
    } else if ((val & 0xFFFF0000) == 0) {
        return byteToHex()[val >> 8 & 0xFF] + byteToHex()[val & 0xFF];
    } else if ((val & 0xFF000000) == 0) {
        return byteToHex()[val >> 16 & 0xFF] + byteToHex()[val >> 8 & 0xFF]
               + byteToHex()[val & 0xFF];
    }

    return byteToHex()[val >> 24 & 0xFF] + byteToHex()[val >> 16 & 0xFF]
           + byteToHex()[val >> 8 & 0xFF] + byteToHex()[val & 0xFF];
}

const std::string
HexUtil::toHex(const std::uint64_t val)
{
    if ((val & 0xFFFFFFFFFFFFFF00L) == 0) {
        return byteToHex()[static_cast<int>((val & 0xFF))];
    } else if ((val & 0xFFFFFFFFFFFF0000L) == 0) {
        return byteToHex()[static_cast<int>((val >> 8 & 0xFF))]
               + byteToHex()[static_cast<int>((val & 0xFF))];
    } else if ((val & 0xFFFFFFFFFF000000L) == 0) {
        return byteToHex()[static_cast<int>((val >> 16 & 0xFF))]
               + byteToHex()[static_cast<int>((val >> 8 & 0xFF))]
               + byteToHex()[static_cast<int>((val & 0xFF))];
    } else if ((val & 0xFFFFFFFF00000000L) == 0) {
        return byteToHex()[static_cast<int>((val >> 24 & 0xFF))]
               + byteToHex()[static_cast<int>((val >> 16 & 0xFF))]
               + byteToHex()[static_cast<int>((val >> 8 & 0xFF))]
               + byteToHex()[static_cast<int>((val & 0xFF))];
    } else if ((val & 0xFFFFFF0000000000L) == 0) {
        return byteToHex()[static_cast<int>((val >> 32 & 0xFF))]
               + byteToHex()[static_cast<int>((val >> 24 & 0xFF))]
               + byteToHex()[static_cast<int>((val >> 16 & 0xFF))]
               + byteToHex()[static_cast<int>((val >> 8 & 0xFF))]
               + byteToHex()[static_cast<int>((val & 0xFF))];
    } else if ((val & 0xFFFF000000000000L) == 0) {
        return byteToHex()[static_cast<int>((val >> 40 & 0xFF))]
               + byteToHex()[static_cast<int>((val >> 32 & 0xFF))]
               + byteToHex()[static_cast<int>((val >> 24 & 0xFF))]
               + byteToHex()[static_cast<int>((val >> 16 & 0xFF))]
               + byteToHex()[static_cast<int>((val >> 8 & 0xFF))]
               + byteToHex()[static_cast<int>((val & 0xFF))];
    } else if ((val & 0xFF00000000000000L) == 0) {
        return byteToHex()[static_cast<int>((val >> 48 & 0xFF))]
               + byteToHex()[static_cast<int>((val >> 40 & 0xFF))]
               + byteToHex()[static_cast<int>((val >> 32 & 0xFF))]
               + byteToHex()[static_cast<int>((val >> 24 & 0xFF))]
               + byteToHex()[static_cast<int>((val >> 16 & 0xFF))]
               + byteToHex()[static_cast<int>((val >> 8 & 0xFF))]
               + byteToHex()[static_cast<int>((val & 0xFF))];
    }

    return byteToHex()[static_cast<int>((val >> 56 & 0xFF))]
           + byteToHex()[static_cast<int>((val >> 48 & 0xFF))]
           + byteToHex()[static_cast<int>((val >> 40 & 0xFF))]
           + byteToHex()[static_cast<int>((val >> 32 & 0xFF))]
           + byteToHex()[static_cast<int>((val >> 24 & 0xFF))]
           + byteToHex()[static_cast<int>((val >> 16 & 0xFF))]
           + byteToHex()[static_cast<int>((val >> 8 & 0xFF))]
           + byteToHex()[static_cast<int>((val & 0xFF))];
}

} /* namespace util */
} /* namespace core */
} /* namespace keyple */
